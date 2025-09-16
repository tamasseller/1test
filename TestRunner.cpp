/*******************************************************************************
 *
 * Copyright (c) 2016, 2017 Tamás Seller. All rights reserved.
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

#include "Registry.h"
#include "TestRunner.h"
#include "Mock.h"

#include "setjmp.h" // Intentionally not <setjmp.h> !

namespace test {

static jmp_buf jmpBuff;

TestHandle* TestRunner::currentTest;
TestOutput* TestRunner::output;
bool TestRunner::failing;

static auto wcMatcherRecursionLimit = 5;

static bool wildcardMatcherWorker(const char* pattern, const char* input, int recLimit)
{
    const char *p = pattern;
    const char *str = input;

    while(true)
    {
        switch(*p)
        {
        case '?':
            if(!*str)
            {
                return false;
            }

            p++;
            str++;
            break;
        case '*':
            if(!recLimit)
            {
                return false;
            }

            do 
            {
                p++;
            }
            while(*p == '*');

            do
            {
                if(wildcardMatcherWorker(p, str, recLimit - 1))
                {
                    return true;
                }
            }
            while(*str++);

            return false;

        default:
            if(*p != *str)
            {
                return false;
            }

            if(*p++ == '\0')
            {
                return true;
            }

            str++;
        }
    }
}

bool TestRunner::runTest(TestHandle* test)
{
    failing = false;
    currentTest = test;

    bool failed = false;
    if(setjmp(jmpBuff))
    {
        failing = false;
        failed = true;
    }
    else
    {
        currentTest->runTest();
    }

    output->reportProgress(currentTest->getName());

    return !failed;
}

bool TestRunner::runAllTests(TestOutput* output, const char* filter)
{
    TestRunner::output = output;
    volatile unsigned int run = 0, failed = 0;

    for(auto it = Registry::first; it; it = it->next)
    {
        if(!filter || wildcardMatcherWorker(filter, it->getName(), wcMatcherRecursionLimit))
        {
            if(!runTest(it))
            {
                failed++;
            }

            run++;
        }
    }

    currentTest = nullptr;
    TestRunner::output = nullptr;

    output->reportFinal(run, failed);

    return failed == 0;
}

void TestRunner::failTest(const char* sourceInfo, const char* text)
{
    if(!failing)
    {
        failing = true;
        output->reportTestFailure(currentTest->getName(), currentTest->getSourceInfo(), sourceInfo, text);
        longjmp(jmpBuff, 1);
    }
}

void TestRunner::checkExpectation(bool condition, const char* sourceInfo, const char* text)
{
    if(!condition)
    {
        failTest(sourceInfo, text);
    }
}

}

