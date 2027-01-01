#define CATCH_CONFIG_MAIN

#include "../../external/catch.hpp"

#include "../src/Vec.h"

#include <stdexcept>
#include <climits>
#include <utility>
#include <cstdlib>
#include <new>

namespace
{
    bool fail_next_array_allocation = false;
}

void* operator new[](std::size_t size)
{
    if (fail_next_array_allocation)
    {
        fail_next_array_allocation = false;
        throw std::bad_alloc();
    }
    if (void* memory = std::malloc(size == 0 ? 1 : size))
        return memory;
    throw std::bad_alloc();
}

void operator delete[](void* memory) noexcept { std::free(memory); }
void operator delete[](void* memory, std::size_t) noexcept { std::free(memory); }

TEST_CASE("erase removes element")
{
   Vec v(5);

    v.push(10);
    v.push(20);
    v.push(30);

    v.erase(1);

    CHECK(v.size() == 2);
    CHECK(v[0] == 10);
    CHECK(v[1] == 30);
}

TEST_CASE("erase removes range")
{
    Vec v(6);

    for (int i = 1; i <= 6; i++)
    {
        v.push(i);
    }

    v.erase(1, 3);

    CHECK(v.size() == 3);

    CHECK(v[0] == 1);
    CHECK(v[1] == 5);
    CHECK(v[2] == 6);
}

TEST_CASE("erase last element")
{
    Vec v(3);

    v.push(1);
    v.push(2);
    v.push(3);

    v.erase(2);

    CHECK(v.size() == 2);
    CHECK(v[0] == 1);
    CHECK(v[1] == 2);
}

TEST_CASE("erase range throws on invalid indices")
{
    Vec v(3);

    v.push(1);
    v.push(2);
    v.push(3);

    REQUIRE_THROWS_AS(v.erase(-1, 1), std::out_of_range);
    REQUIRE_THROWS_AS(v.erase(0, 5), std::out_of_range);
}

TEST_CASE("erase first element")
{
    Vec v(3);

    v.push(1);
    v.push(2);
    v.push(3);

    v.erase(0);

    CHECK(v.size() == 2);
    CHECK(v[0] == 2);
    CHECK(v[1] == 3);
}

TEST_CASE("push increases size and stores values")
{
    Vec v(1);

    v.push(10);
    v.push(20);
    v.push(30);

    REQUIRE(v.size() == 3);

    CHECK(v.get(0) == 10);
    CHECK(v.get(1) == 20);
    CHECK(v.get(2) == 30);
}

TEST_CASE("Constructor initializes empty vector")
{
    Vec v(10);

    CHECK(v.size() == 0);
    CHECK(v.capacity() == 10);
    CHECK(v.empty());
}

TEST_CASE("Move assignment transfers ownership")
{
    Vec a(2);

    a.push(10);
    a.push(20);

    Vec b(1);

    b = std::move(a);

    CHECK(b.size() == 2);
    CHECK(b[0] == 10);
    CHECK(b[1] == 20);

    CHECK(a.size() == 0);
    CHECK(a.capacity() == 0);
}

TEST_CASE("Move assignment replaces existing contents")
{
    Vec a(2);
    a.push(1);
    a.push(2);

    Vec b(3);
    b.push(10);
    b.push(20);
    b.push(30);

    b = std::move(a);

    CHECK(b.size() == 2);
    CHECK(b[0] == 1);
    CHECK(b[1] == 2);

    CHECK(a.size() == 0);
    CHECK(a.capacity() == 0);
}

TEST_CASE("Self move assignment")
{
    Vec v(2);

    v.push(1);
    v.push(2);

    v = std::move(v);

    CHECK(v.size() == 2);
    CHECK(v[0] == 1);
    CHECK(v[1] == 2);
}

TEST_CASE("Negative capacity throws")
{
    REQUIRE_THROWS_AS(
        Vec(-1),
        std::invalid_argument
    );
}

TEST_CASE("push updates size")
{
    Vec v(2);

    v.push(1);
    v.push(2);

    CHECK(v.size() == 2);
    CHECK(v.capacity() >= 2);
}

TEST_CASE("Copy constructor performs deep copy")
{
    Vec a(1);

    a.push(5);

    Vec b = a;

    a[0] = 99;

    CHECK(b[0] == 5);
}

TEST_CASE("Move constructor transfers ownership")
{
    Vec a(2);

    a.push(1);
    a.push(2);

    Vec b(std::move(a));

    CHECK(b.size() == 2);
    CHECK(b[0] == 1);
    CHECK(b[1] == 2);

    CHECK(a.size() == 0);
}

TEST_CASE("Assignment operator performs deep copy")
{
    Vec a(1);
    a.push(10);

    Vec b(1);

    b = a;

    a[0] = 20;

    CHECK(b[0] == 10);
}

TEST_CASE("get throws on invalid index")
{
    Vec v(1);

    REQUIRE_THROWS_AS(
        v.get(0),
        std::out_of_range
    );
}

TEST_CASE("operator[] throws on invalid index")
{
    Vec v(1);

    REQUIRE_THROWS_AS(
        v[0],
        std::out_of_range
    );
}

TEST_CASE("reserve preserves size and elements")
{
    Vec v(1);
    v.push(1);
    v.push(2);
    v.push(3);

    const int old_size = v.size();
    v.reserve(10);

    CHECK(v.size() == old_size);
    CHECK(v.capacity() >= 10);
    CHECK(v[0] == 1);
    CHECK(v[1] == 2);
    CHECK(v[2] == 3);
}

TEST_CASE("sum computes total")
{
    Vec v(3);

    v.push(1);
    v.push(2);
    v.push(3);

    CHECK(v.sum() == 6);
}

TEST_CASE("avg computes mean")
{
    Vec v(3);

    v.push(2);
    v.push(4);
    v.push(6);

    CHECK(v.avg() == Approx(4.0));
}

TEST_CASE("reverse flips vector")
{
    Vec v(3);

    v.push(1);
    v.push(2);
    v.push(3);

    v.reverse();

    CHECK(v[0] == 3);
    CHECK(v[1] == 2);
    CHECK(v[2] == 1);
}

TEST_CASE("reverse range reverses subsection")
{
    Vec v(5);

    for(int i=1;i<=5;i++)
        v.push(i);

    v.reverse(1,3);

    CHECK(v[0] == 1);
    CHECK(v[1] == 4);
    CHECK(v[2] == 3);
    CHECK(v[3] == 2);
    CHECK(v[4] == 5);
}

TEST_CASE("rotate right")
{
    Vec v(4);

    v.push(1);
    v.push(2);
    v.push(3);
    v.push(4);

    v.rotate(1);

    CHECK(v[0] == 4);
    CHECK(v[1] == 1);
    CHECK(v[2] == 2);
    CHECK(v[3] == 3);
}

TEST_CASE("linear search finds existing value")
{
    Vec v(3);

    v.push(1);
    v.push(2);
    v.push(3);

    CHECK(v.linearSearch(2));
    CHECK_FALSE(v.linearSearch(99));
}

TEST_CASE("binary search returns index")
{
    Vec v(5);

    v.push(1);
    v.push(3);
    v.push(5);
    v.push(7);
    v.push(9);

    CHECK(v.binarySearch(5) == 2);
    CHECK(v.binarySearch(99) == -1);
}

TEST_CASE("empty vector behavior")
{
    Vec v(1);

    CHECK(v.empty());

    REQUIRE_THROWS(v.first());
    REQUIRE_THROWS(v.last());
}

TEST_CASE("first and last return correct values")
{
    Vec v(3);

    v.push(1);
    v.push(2);
    v.push(3);

    CHECK(v.first() == 1);
    CHECK(v.last() == 3);
}

TEST_CASE("clear empties vector")
{
    Vec v(3);

    v.push(1);
    v.push(2);

    v.clear();

    CHECK(v.empty());
    CHECK(v.size() == 0);
}

TEST_CASE("pop removes last element")
{
    Vec v(3);

    v.push(1);
    v.push(2);

    v.pop();

    CHECK(v.size() == 1);
    CHECK(v.last() == 1);
}

TEST_CASE("resize shrinks logical size without shrinking capacity")
{
    Vec v(5);
    for (int i = 1; i <= 5; ++i)
        v.push(i);

    const int old_capacity = v.capacity();
    v.resize(3);

    CHECK(v.size() == 3);
    CHECK(v.capacity() == old_capacity);
    CHECK(v[0] == 1);
    CHECK(v[1] == 2);
    CHECK(v[2] == 3);
}

TEST_CASE("resize to zero empties vector but retains capacity")
{
    Vec v(3);
    v.push(1);
    v.push(2);

    v.resize(0);

    CHECK(v.capacity() == 3);
    CHECK(v.empty());
}

TEST_CASE("pop on empty vector is safe")
{
    Vec v(1);

    CHECK(v.empty());

    v.pop();

    CHECK(v.empty());
    CHECK(v.size() == 0);
}

TEST_CASE("moved-from vector remains valid")
{
    Vec a(2);

    a.push(10);
    a.push(20);

    Vec b(std::move(a));

    CHECK(a.size() == 0);
    CHECK(a.capacity() == 0);

    CHECK(b.size() == 2);
    CHECK(b[0] == 10);
    CHECK(b[1] == 20);
}

TEST_CASE("binary search on empty vector")
{
    Vec v(1);

    CHECK(v.binarySearch(5) == -1);
}

TEST_CASE("binary search finds boundary elements")
{
    Vec v(5);

    v.push(1);
    v.push(3);
    v.push(5);
    v.push(7);
    v.push(9);

    CHECK(v.binarySearch(1) == 0);
    CHECK(v.binarySearch(9) == 4);
}

TEST_CASE("rotate by length does nothing")
{
    Vec v(4);

    v.push(1);
    v.push(2);
    v.push(3);
    v.push(4);

    v.rotate(4);

    CHECK(v[0] == 1);
    CHECK(v[1] == 2);
    CHECK(v[2] == 3);
    CHECK(v[3] == 4);
}

TEST_CASE("negative rotation rotates left")
{
    Vec v(4);

    v.push(1);
    v.push(2);
    v.push(3);
    v.push(4);

    v.rotate(-1);

    CHECK(v[0] == 2);
    CHECK(v[1] == 3);
    CHECK(v[2] == 4);
    CHECK(v[3] == 1);
}

TEST_CASE("iterators support range based loops")
{
    Vec v(4);

    v.push(1);
    v.push(2);
    v.push(3);
    v.push(4);

    int total = 0;

    for (int value : v)
        total += value;

    CHECK(total == 10);
}

TEST_CASE("reverse single element vector")
{
    Vec v(1);

    v.push(42);

    v.reverse();

    CHECK(v.size() == 1);
    CHECK(v[0] == 42);
}

TEST_CASE("reverse throws on invalid range")
{
    Vec v(3);

    v.push(1);
    v.push(2);
    v.push(3);

    REQUIRE_THROWS_AS(
        v.reverse(-1, 2),
        std::out_of_range
    );

    REQUIRE_THROWS_AS(
        v.reverse(1, 10),
        std::out_of_range
    );

    REQUIRE_THROWS_AS(
        v.reverse(2, 1),
        std::out_of_range
    );
}

TEST_CASE("sum of empty vector is zero")
{
    Vec v(1);

    CHECK(v.sum() == 0);
}

TEST_CASE("average of empty vector is zero")
{
    Vec v(1);

    CHECK(v.avg() == Approx(0.0));
}

TEST_CASE("resize rejects negative capacity")
{
    Vec v(3);
    v.push(10);
    v.push(20);

    REQUIRE_THROWS_AS(
        v.resize(-5),
        std::invalid_argument
    );

    CHECK(v.size() == 2);
    CHECK(v.capacity() == 3);
    CHECK(v[0] == 10);
    CHECK(v[1] == 20);
}

TEST_CASE("resize with unchanged capacity preserves storage and changes size")
{
    Vec v(3);
    v.push(10);
    v.push(20);
    int* original = v.begin();

    v.resize(3);

    CHECK(v.begin() == original);
    CHECK(v.size() == 3);
    CHECK(v.capacity() == 3);
    CHECK(v[2] == 0);
}

TEST_CASE("moved-from vector supports push")
{
    Vec a(2);
    a.push(10);

    Vec b(std::move(a));

    a.push(20);

    CHECK(a.size() == 1);
    CHECK(a[0] == 20);

    CHECK(b.size() == 1);
    CHECK(b[0] == 10);
}

TEST_CASE("copy assignment replaces existing contents")
{
    Vec a(3);
    a.push(10);
    a.push(20);

    Vec b(2);
    b.push(99);

    b = a;

    CHECK(b.size() == 2);
    CHECK(b[0] == 10);
    CHECK(b[1] == 20);

    a[0] = 100;

    CHECK(b[0] == 10);
}

TEST_CASE("self copy assignment preserves contents")
{
    Vec v(2);
    v.push(10);
    v.push(20);

    v = v;

    CHECK(v.size() == 2);
    CHECK(v[0] == 10);
    CHECK(v[1] == 20);
}

TEST_CASE("erase rejects invalid index")
{
    Vec v(2);
    v.push(10);
    v.push(20);

    REQUIRE_THROWS_AS(
        v.erase(-1),
        std::out_of_range
    );

    REQUIRE_THROWS_AS(
        v.erase(2),
        std::out_of_range
    );

    CHECK(v.size() == 2);
}

TEST_CASE("const vector supports read access")
{
    Vec v(2);
    v.push(10);
    v.push(20);

    const Vec& cv = v;

    CHECK(cv[0] == 10);
    CHECK(cv.get(1) == 20);
    CHECK(cv.first() == 10);
    CHECK(cv.last() == 20);
}

TEST_CASE("copying moved-from vector produces empty vector")
{
    Vec a(2);
    a.push(10);

    Vec b(std::move(a));
    Vec c(a);

    CHECK(c.empty());
    CHECK(c.size() == 0);

    c.push(30);

    CHECK(c.size() == 1);
    CHECK(c[0] == 30);
    CHECK(b[0] == 10);
}

TEST_CASE("erase range accepts reversed indices")
{
    Vec v(5);

    for (int i = 1; i <= 5; i++)
    {
        v.push(i);
    }

    v.erase(3, 1);

    CHECK(v.size() == 2);
    CHECK(v[0] == 1);
    CHECK(v[1] == 5);
}


TEST_CASE("reserve does not shrink capacity")
{
    Vec v(8);
    v.push(7);
    v.reserve(4);

    CHECK(v.capacity() == 8);
    CHECK(v.size() == 1);
    CHECK(v[0] == 7);
}

TEST_CASE("resize fills new elements with the supplied value")
{
    Vec v(1);
    v.push(4);
    v.resize(4, 99);

    REQUIRE(v.size() == 4);
    CHECK(v[0] == 4);
    CHECK(v[1] == 99);
    CHECK(v[2] == 99);
    CHECK(v[3] == 99);
}

TEST_CASE("resize grows capacity without losing existing elements")
{
    Vec v(1);
    v.push(12);
    v.push(24);
    v.resize(6, -3);

    CHECK(v.size() == 6);
    CHECK(v.capacity() >= 6);
    CHECK(v[0] == 12);
    CHECK(v[1] == 24);
    CHECK(v[2] == -3);
    CHECK(v[5] == -3);
}

TEST_CASE("shrink_to_fit reduces capacity to size")
{
    Vec v(12);
    v.push(3);
    v.push(6);
    v.push(9);

    v.shrink_to_fit();

    CHECK(v.capacity() == v.size());
    CHECK(v.size() == 3);
    CHECK(v[0] == 3);
    CHECK(v[1] == 6);
    CHECK(v[2] == 9);
}

TEST_CASE("shrink_to_fit on empty vector releases storage")
{
    Vec v(6);
    v.shrink_to_fit();

    CHECK(v.empty());
    CHECK(v.capacity() == 0);
}

TEST_CASE("push after shrink_to_fit on empty vector")
{
    Vec v(5);
    v.shrink_to_fit();
    v.push(42);

    REQUIRE(v.size() == 1);
    CHECK(v[0] == 42);
    CHECK(v.capacity() >= 1);
}

TEST_CASE("push after shrink_to_fit on non-empty vector")
{
    Vec v(10);
    v.push(1);
    v.push(2);
    v.shrink_to_fit();
    v.push(3);

    CHECK(v.size() == 3);
    CHECK(v[0] == 1);
    CHECK(v[1] == 2);
    CHECK(v[2] == 3);
}

TEST_CASE("moved-from vector can be reused repeatedly")
{
    Vec original(3);
    original.push(8);
    Vec moved(std::move(original));

    original.push(13);
    original.push(21);

    CHECK(original.size() == 2);
    CHECK(original[0] == 13);
    CHECK(original[1] == 21);
    CHECK(moved.size() == 1);
    CHECK(moved[0] == 8);
}

TEST_CASE("move-assigned-from vector can be reused")
{
    Vec source(2);
    source.push(17);
    Vec destination(4);
    destination = std::move(source);

    source.push(23);

    CHECK(source.size() == 1);
    CHECK(source[0] == 23);
    CHECK(destination.size() == 1);
    CHECK(destination[0] == 17);
}

TEST_CASE("reserve rejects negative capacity without changing vector")
{
    Vec v(3);
    v.push(5);
    REQUIRE_THROWS_AS(v.reserve(-1), std::invalid_argument);

    CHECK(v.size() == 1);
    CHECK(v.capacity() == 3);
    CHECK(v[0] == 5);
}

TEST_CASE("resize rejects negative size without changing vector")
{
    Vec v(3);
    v.push(5);
    REQUIRE_THROWS_AS(v.resize(-1), std::invalid_argument);

    CHECK(v.size() == 1);
    CHECK(v.capacity() == 3);
    CHECK(v[0] == 5);
}

TEST_CASE("copy assignment preserves destination when allocation fails")
{
    Vec source(3);
    source.push(10);
    source.push(20);

    Vec destination(2);
    destination.push(99);

    fail_next_array_allocation = true;
    REQUIRE_THROWS_AS(destination = source, std::bad_alloc);

    CHECK(destination.size() == 1);
    CHECK(destination[0] == 99);
    CHECK(destination.capacity() == 2);
    CHECK(source.size() == 2);
    CHECK(source[0] == 10);
}


TEST_CASE("resize at the integer capacity boundary preserves state on allocation failure")
{
    Vec v(3);
    v.push(11);
    v.push(22);

    fail_next_array_allocation = true;
    REQUIRE_THROWS_AS(v.resize(INT_MAX), std::bad_alloc);

    CHECK(v.size() == 2);
    CHECK(v.capacity() == 3);
    CHECK(v[0] == 11);
    CHECK(v[1] == 22);
}
