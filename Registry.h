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

#ifndef REGISTRY_H_
#define REGISTRY_H_

namespace test {

struct TestHandle
{
    virtual void runTest() = 0;
    virtual const char* getSourceInfo() const = 0;
    virtual const char* getName() const = 0;
    inline virtual ~TestHandle() {}

    TestHandle* const next;
    inline TestHandle(decltype(next) next): next(next) {}
};

struct Registry {
    static inline TestHandle* first;

    template <class Child>
    struct StaticElement: TestHandle {
        static Child instance;

        inline StaticElement(): TestHandle(first) {
            first = this;
        }
    };
};

template <class Child>
Child Registry::StaticElement<Child>::instance;

}

#endif /* REGISTRY_H_ */
