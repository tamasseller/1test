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

#include "TraceOutput.h"
#include "Trace.h"

using namespace test;

TraceOutput TraceOutput::instance;

void TraceOutput::reportProgress(const char* name) {
    trace::info() << "Completed test #" << ++testCounter << ": " << name;
}

void TraceOutput::reportTestFailure(const char* testName, const char* sourceInfo, const char *failureSourceInfo, const char *text)
{
    trace::warn() << test::endl << "Test '" << testName << "' (" << sourceInfo <<  ")" << test::endl << test::endl
        << "    failed at " << failureSourceInfo << ((text) ? ": " : "") << ((text) ? text : "") << test::endl;
}

void TraceOutput::reportFinal(uint32_t normal, uint32_t failure)
{
    if(failure)
    {
        trace::info() << test::endl << "ERROR: " << failure << " of " << normal << " tests failed !" << test::endl;
    }
    else if(normal)
    {
        trace::info() << test::endl << "OK: all " << normal << " tests have been ran successfully." << test::endl;
    }
    else
    {
        trace::info() << test::endl << "No tests registered to run !" << test::endl;
    }
}
