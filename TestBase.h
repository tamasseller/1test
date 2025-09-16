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

#ifndef TESTBASE_H_
#define TESTBASE_H_

#include "Registry.h"
#include "Mock.h"

#include <stddef.h>

namespace test {

template<class Child>
class TestBase: public Registry::StaticElement<Child> {
protected:
    inline void run();
    inline void dummy() {}
};

class TestGroupBase {
    public:
        inline void testSetup() {}
        inline void testTeardown() {}
};

}

template<class Child>
inline void test::TestBase<Child>::run()
{
    Child* child = static_cast<Child*>(this);

    MockExpectPool::clear();

    child->testSetup();
    child->testBody();
    child->testTeardown();

    MockExpectPool::check();
}


#endif /* TESTBASE_H_ */
