/*******************************************************************************
 *
 * Copyright (c) 2021 Tamás Seller. All rights reserved.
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

#include "PrintfOutput.h"

#include <iostream>
#include <iomanip>

using namespace test;

PrintfOutput PrintfOutput::instance;

void PrintfOutput::reportProgress()
{
    std::cout << ((++nDots % 64 == 0) ? ".\n" : ".") << std::flush;
}

void PrintfOutput::reportTestFailure(const char* testName, const char* sourceInfo, const char *failureSourceInfo, const char *text)
{
    std::cout << std::endl << "Test '"  << testName << "' (" << sourceInfo <<  ")" << std::endl << std::endl;
    std::cout << "    failed at " << failureSourceInfo << (text ? std::string(": ") + text : std::string("")) << std::endl << std::endl;
}

void PrintfOutput::reportFinal(uint32_t normal, uint32_t failure)
{
    std::cout << std::endl << std::endl;

    if(failure)
    {
        std::cout << "ERROR: " << failure << " of " << normal << " tests failed !";
    }
    else if(normal)
    {
        std::cout << "OK: all " << normal << " tests have been ran successfully.";
    }
    else
    {
        std::cout << "No tests registered to run !";
    }

    std::cout << std::endl << std::endl;
}
