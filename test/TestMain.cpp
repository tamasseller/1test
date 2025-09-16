/*******************************************************************************
 *
 * Copyright (c) 2016 Tamás Seller. All rights reserved.
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program.  If not, see <http://www.gnu.org/licenses/>.
 *
 *******************************************************************************/

#include "TestRunner.h"
#include "TestOutput.h"

#include <cstring>
#include <iostream>
#include <list>
#include <algorithm>

using namespace test;

struct FailureRecord
{
    std::string testName;
    std::string sourceInfo;
    std::string failureSourceInfo;
    std::string text;

    inline FailureRecord (const char* testName, const char* sourceInfo, const char *failureSourceInfo, const char *text):
            testName(testName), text(text) 
    {
        this->sourceInfo = rindex(sourceInfo, '/') ? rindex(sourceInfo, '/') + 1: sourceInfo;
        this->failureSourceInfo = rindex(failureSourceInfo, '/') ? rindex(failureSourceInfo, '/') + 1: failureSourceInfo;
    }

    bool operator ==(const FailureRecord& other) const {
        return sourceInfo + testName + failureSourceInfo + text == other.sourceInfo + other.testName + other.failureSourceInfo + other.text;
    }
};

////
////
////

bool printActualFailureRecords = false;

int testsExpected = 48;

std::list<FailureRecord> expectedFailures
{
    FailureRecord("BodyNotOk@Group", "TestGroups.cpp:47", "TestGroups.cpp:28", "Expectation: 'ok' failed"),
    FailureRecord("CapacityOverload@Mock", "TestMock.cpp:196", "TestMock.cpp:199", "Mock - pool is full"),
    FailureRecord("CheckFalse", "TestNoGroup.cpp:29", "TestNoGroup.cpp:30", "Expectation: 'false' failed"),
    FailureRecord("CheckWithText", "TestNoGroup.cpp:41", "TestNoGroup.cpp:42", "Expectation: '\"Message can be hacked here\", true == false' failed"),
    FailureRecord("DisabledIndependentUnexpected@Mock", "TestMock.cpp:189", "--- Finalization ---", "Mock - unmet expectations"),
    FailureRecord("EmptyMessageFailure", "TestNoGroup.cpp:33", "TestNoGroup.cpp:34", ""),
    FailureRecord("Incomplete@Mock", "TestMock.cpp:31", "--- Finalization ---", "Mock - unmet expectations"),
    FailureRecord("IndependentSourcesFail@Mock", "TestMock.cpp:72", "TestMock.cpp:75", "Mock - unexpected call"),
    FailureRecord("MultipleIncomplete@Mock", "TestMock.cpp:44", "--- Finalization ---", "Mock - unmet expectations"),
    FailureRecord("NonEmptyMessageFailure", "TestNoGroup.cpp:37", "TestNoGroup.cpp:38", "NonEmpty"),
    FailureRecord("ParametricTest2@ParametricGroup1", "TestGenericSuite.cpp:41", "TestGenericSuite.cpp:43", "Expectation: '!this->ok' failed"),
    FailureRecord("ParametricTest2@ParametricGroup1", "TestGenericSuite.cpp:41", "TestGenericSuite.cpp:43", "Expectation: '!this->ok' failed"),
    FailureRecord("ParametricTest3@ParametricGroup2", "TestGenericSuite.cpp:51", "TestGenericSuite.cpp:53", "Expectation: 'this->ok' failed"),
    FailureRecord("ParametricTest3@ParametricGroup2", "TestGenericSuite.cpp:51", "TestGenericSuite.cpp:53", "Expectation: 'this->ok' failed"),
    FailureRecord("ParamsDataWrongLength@Mock", "TestMock.cpp:148", "TestMock.cpp:153", "Mock - data block parameter error"),
    FailureRecord("ParamsDataWrong@Mock", "TestMock.cpp:140", "TestMock.cpp:145", "Mock - data block parameter error"),
    FailureRecord("ParamsNonconstStringWrong@Mock", "TestMock.cpp:210", "TestMock.cpp:215", "Mock - string parameter error"),
    FailureRecord("ParamsNoParamConsumed@Mock", "TestMock.cpp:90", "--- Finalization ---", "Mock - unmet expectations"),
    FailureRecord("ParamsNoParamExpected@Mock", "TestMock.cpp:84", "TestMock.cpp:87", "Mock - parameter error"),
    FailureRecord("ParamsPointerWrong@Mock", "TestMock.cpp:163", "TestMock.cpp:167", "Mock - pointer parameter error"),
    FailureRecord("ParamsStringWrong@Mock", "TestMock.cpp:116", "TestMock.cpp:121", "Mock - string parameter error"),
    FailureRecord("ParamsWrong@Mock", "TestMock.cpp:102", "TestMock.cpp:105", "Mock - parameter error"),
    FailureRecord("SetupNotOk@OtherGroup", "TestGroups.cpp:60", "TestGroups.cpp:56", "User message"),
    FailureRecord("TeardownNotOk@Group", "TestGroups.cpp:44", "TestGroups.cpp:28", "Expectation: 'ok' failed"),
    FailureRecord("Unexpected@Mock", "TestMock.cpp:58", "TestMock.cpp:60", "Mock - unexpected call"),
    FailureRecord("WrongOrder@Mock", "TestMock.cpp:51", "TestMock.cpp:55", "Mock - unexpected call"),
};

////
////
////

struct MetaTestOutput: public TestOutput
{
    uint32_t progress = 0;
    uint32_t normal = 0;
    uint32_t failed = 0;

    std::list<FailureRecord> failures;

    virtual void reportProgress() override {
        progress++;
    }

    virtual void reportTestFailure(const char* testName, const char* sourceInfo, const char *failureSourceInfo, const char* text) override
    {
        FailureRecord record(testName, sourceInfo, failureSourceInfo, text);

        if(printActualFailureRecords)
            std::cout << "FailureRecord(\"" << record.testName << "\", \"" << record.sourceInfo << "\", \"" <<  record.failureSourceInfo << "\", \"" << record.text << "\")," << std::endl;

        failures.push_back(record);
    }

    virtual void reportFinal(uint32_t normal, uint32_t failure) override
    {
        this->normal = normal;
        this->failed = failure;
    }

    virtual inline ~MetaTestOutput() {}
};

int main(int ac, char** av)
{
    MetaTestOutput output1, output2;

    int ret = 0;

    if(test::TestRunner::runAllTests(&output1, "*Sanit?") == false)
    {
        std::cerr << "runAllTests return value error" << std::endl;
        ret = -1;
    }
    else if(1 != output1.normal)
    {
        std::cerr << "number of tests error (expected " << testsExpected << " got " << output2.normal << ")" << std::endl;
        ret = -1;
    }
    else if(test::TestRunner::runAllTests(&output2) == true)
    {
        std::cerr << "runAllTests return value error" << std::endl;
        ret = -1;
    }
    else if(testsExpected != output2.normal)
    {
        std::cerr << "number of tests error (expected " << testsExpected << " got " << output2.normal << ")" << std::endl;
        ret = -1;
    }
    else if(testsExpected != output2.progress)
    {
        std::cerr << "progress reporting error (expected " << testsExpected << " got " << output2.progress << ")" << std::endl;
        ret = -1;
    }
    else if(expectedFailures.size() != output2.failed)
    {
        std::cerr << "final number of failures reporting error (expected " << expectedFailures.size() << " got " << output2.failed << ")" << std::endl;
        ret = -1;
    }
    else if(expectedFailures.size() != output2.failures.size())
    {
        std::cerr << "number of failures error (expected " << expectedFailures.size() << " got " << output2.failures.size() << ")" << std::endl;
        ret = -1;
    }
    else
    {
        for(auto &x: expectedFailures)
        {
            auto y = std::find_if(output2.failures.begin(), output2.failures.end(), [&](const FailureRecord& one)
            {
                return one.testName == x.testName;
            });

            if(y == output2.failures.end())
            {
                std::cerr << "missing failure (" << x.testName << ")" << std::endl;
                ret = -1;
            }
            else if(!(*y == x))
            {
                std::cerr << "mismatching ";

                if((*y).sourceInfo != x.sourceInfo)
                {
                    std::cerr << "test location (expected " << x.sourceInfo << " got " << (*y).sourceInfo << ")";
                }
                else if((*y).failureSourceInfo != x.failureSourceInfo)
                {
                    std::cerr << "failure location (expected " << x.failureSourceInfo << " got " << (*y).failureSourceInfo << ")";
                }
                else if((*y).text != x.text)
                {
                    std::cerr << "message (expected '" << x.text << "' got '" << (*y).text << "')";
                }

                std::cerr << " for test " << x.testName << std::endl;
                ret = -1;
            }
        }

        if(!ret)
        {
            std::cerr << "OK (expected and got " << output2.failures.size() << " failures out of " << testsExpected << " tests with correct reports)" << std::endl;
        }
    }

    return ret;
}
