#define CATCH_CONFIG_MAIN

#include "../../external/catch.hpp"

#include "../src/LinkedList.h"

#include <stdexcept>
#include <utility>
#include <cstdlib>
#include <new>

namespace
{
    int allocations_before_failure = -1;
}

void* operator new(std::size_t size)
{
    if (allocations_before_failure == 0)
    {
        allocations_before_failure = -1;
        throw std::bad_alloc();
    }
    if (allocations_before_failure > 0)
        --allocations_before_failure;
    if (void* memory = std::malloc(size == 0 ? 1 : size))
        return memory;
    throw std::bad_alloc();
}

void* operator new(std::size_t size, const std::nothrow_t&) noexcept
{
    try
    {
        return ::operator new(size);
    }
    catch (...)
    {
        return nullptr;
    }
}

void operator delete(void* memory, const std::nothrow_t&) noexcept
{
    ::operator delete(memory);
}

void operator delete(void* memory) noexcept { std::free(memory); }
void operator delete(void* memory, std::size_t) noexcept { std::free(memory); }

TEST_CASE("Default constructor creates empty list")
{
    LinkedList L;

    REQUIRE(L.empty());
    REQUIRE(L.size() == 0);
}

TEST_CASE("Self assignment")
{
    LinkedList L;

    L.append(10);
    L.append(20);

    L = L;

    REQUIRE(L.size() == 2);
    REQUIRE(L[0] == 10);
    REQUIRE(L[1] == 20);
}

TEST_CASE("Copy constructor performs deep copy")
{
    LinkedList original;

    original.append(10);
    original.append(20);

    LinkedList copy(original);

    copy[0] = 999;

    REQUIRE(original[0] == 10);
    REQUIRE(copy[0] == 999);
}

TEST_CASE("Copy assignment performs deep copy")
{
    LinkedList original;

    original.append(1);
    original.append(2);

    LinkedList copy;

    copy = original;

    copy[0] = 100;

    REQUIRE(original[0] == 1);
    REQUIRE(copy[0] == 100);
}

TEST_CASE("Move constructor transfers ownership")
{
    LinkedList original;

    original.append(1);
    original.append(2);

    LinkedList moved(std::move(original));

    REQUIRE(moved.size() == 2);

    REQUIRE(original.empty());
}
TEST_CASE("Move assignment transfers ownership")
{
    LinkedList original;

    original.append(1);
    original.append(2);

    LinkedList moved;

    moved = std::move(original);

    REQUIRE(moved.size() == 2);

    REQUIRE(original.empty());
}

TEST_CASE("Operator[] throws for invalid index")
{
    LinkedList L;

    L.append(10);

    REQUIRE_THROWS_AS(
        L[-1],
        std::out_of_range);

    REQUIRE_THROWS_AS(
        L[1],
        std::out_of_range);
}

TEST_CASE("Append increases size")
{
    LinkedList L;

    L.append(10);
    L.append(20);
    L.append(30);

    REQUIRE(L.size() == 3);

    REQUIRE(L[0] == 10);
    REQUIRE(L[1] == 20);
    REQUIRE(L[2] == 30);
}

TEST_CASE("Prepend inserts at beginning")
{
    LinkedList L;

    L.prepend(10);
    L.prepend(20);
    L.prepend(30);

    REQUIRE(L.size() == 3);

    REQUIRE(L[0] == 30);
    REQUIRE(L[1] == 20);
    REQUIRE(L[2] == 10);
}

TEST_CASE("Front and back return correct elements")
{
    LinkedList L;

    L.append(10);
    L.append(20);
    L.append(30);

    REQUIRE(L.front() == 10);
    REQUIRE(L.back() == 30);
}

TEST_CASE("Front throws for empty list")
{
    LinkedList L;

    REQUIRE_THROWS_AS(
        L.front(),
        std::logic_error);
}

TEST_CASE("Back throws for empty list")
{
    LinkedList L;

    REQUIRE_THROWS_AS(
        L.back(),
        std::logic_error);
}

TEST_CASE("Clear removes all elements")
{
    LinkedList L;

    L.append(1);
    L.append(2);
    L.append(3);

    L.clear();

    REQUIRE(L.empty());
    REQUIRE(L.size() == 0);

    REQUIRE_THROWS_AS(
        L.front(),
        std::logic_error);
}

TEST_CASE("Resize grows list")
{
    LinkedList L;

    L.append(1);
    L.append(2);

    L.resize(5);

    REQUIRE(L.size() == 5);

    REQUIRE(L[0] == 1);
    REQUIRE(L[1] == 2);
    REQUIRE(L[2] == 0);
    REQUIRE(L[3] == 0);
    REQUIRE(L[4] == 0);
}

TEST_CASE("Resize shrinks list")
{
    LinkedList L;

    for(int i = 1; i <= 5; i++)
    {
        L.append(i);
    }

    L.resize(3);

    REQUIRE(L.size() == 3);

    REQUIRE(L[0] == 1);
    REQUIRE(L[1] == 2);
    REQUIRE(L[2] == 3);
}

TEST_CASE("Erase removes one element")
{
    LinkedList L;

    L.append(1);
    L.append(2);
    L.append(3);
    L.append(4);

    L.erase(1);

    REQUIRE(L.size() == 3);

    REQUIRE(L[0] == 1);
    REQUIRE(L[1] == 3);
    REQUIRE(L[2] == 4);
}

TEST_CASE("Erase range removes multiple elements")
{
    LinkedList L;

    for(int i = 1; i <= 6; i++)
    {
        L.append(i);
    }

    L.erase(1, 3);

    REQUIRE(L.size() == 3);

    REQUIRE(L[0] == 1);
    REQUIRE(L[1] == 5);
    REQUIRE(L[2] == 6);
}

TEST_CASE("Copy assignment replaces existing contents")
{
    LinkedList a;
    a.append(10);
    a.append(20);

    LinkedList b;
    b.append(99);
    b.append(88);
    b.append(77);

    b = a;

    REQUIRE(b.size() == 2);
    CHECK(b[0] == 10);
    CHECK(b[1] == 20);

    a[0] = 100;
    CHECK(b[0] == 10);
}

TEST_CASE("Copying an empty list")
{
    LinkedList a;
    LinkedList b(a);

    CHECK(b.empty());
    CHECK(b.size() == 0);

    b.append(10);

    CHECK(b.size() == 1);
    CHECK(b.front() == 10);
    CHECK(b.back() == 10);
}

TEST_CASE("Copying a moved-from list")
{
    LinkedList a;
    a.append(10);

    LinkedList b(std::move(a));
    LinkedList c(a);

    CHECK(c.empty());

    c.append(20);

    CHECK(c.front() == 20);
    CHECK(c.back() == 20);
    CHECK(b.front() == 10);
}

TEST_CASE("Move assignment replaces existing contents")
{
    LinkedList a;
    a.append(10);
    a.append(20);

    LinkedList b;
    b.append(99);

    b = std::move(a);

    CHECK(b.size() == 2);
    CHECK(b.front() == 10);
    CHECK(b.back() == 20);

    CHECK(a.empty());

    a.append(30);
    CHECK(a.front() == 30);
}

TEST_CASE("Resize to zero clears the list")
{
    LinkedList L;

    L.append(1);
    L.append(2);
    L.append(3);

    L.resize(0);

    CHECK(L.empty());
    CHECK(L.size() == 0);

    REQUIRE_THROWS_AS(L.front(), std::logic_error);
    REQUIRE_THROWS_AS(L.back(), std::logic_error);

    L.append(10);

    CHECK(L.front() == 10);
    CHECK(L.back() == 10);
}

TEST_CASE("Resize shrinks to one element")
{
    LinkedList L;

    for (int i = 1; i <= 5; i++)
    {
        L.append(i);
    }

    L.resize(1);

    CHECK(L.size() == 1);
    CHECK(L.front() == 1);
    CHECK(L.back() == 1);

    L.append(99);

    CHECK(L.size() == 2);
    CHECK(L.back() == 99);
}

TEST_CASE("Erase entire range")
{
    LinkedList L;

    L.append(1);
    L.append(2);
    L.append(3);

    L.erase(0, 2);

    CHECK(L.empty());
    CHECK(L.size() == 0);

    L.append(10);

    CHECK(L.front() == 10);
    CHECK(L.back() == 10);
}

TEST_CASE("Erase range containing tail")
{
    LinkedList L;

    for (int i = 1; i <= 5; i++)
    {
        L.append(i);
    }

    L.erase(2, 4);

    CHECK(L.size() == 2);
    CHECK(L.front() == 1);
    CHECK(L.back() == 2);

    L.append(99);

    CHECK(L.size() == 3);
    CHECK(L.back() == 99);
}

TEST_CASE("Erase accepts reversed range indices")
{
    LinkedList L;

    for (int i = 1; i <= 5; i++)
    {
        L.append(i);
    }

    L.erase(3, 1);

    CHECK(L.size() == 2);
    CHECK(L[0] == 1);
    CHECK(L[1] == 5);
}

TEST_CASE("Invalid operations preserve list contents")
{
    LinkedList L;

    L.append(10);
    L.append(20);
    L.append(30);

    REQUIRE_THROWS_AS(
        L.resize(-1),
        std::invalid_argument
    );

    REQUIRE_THROWS_AS(
        L.erase(-1),
        std::out_of_range
    );

    REQUIRE_THROWS_AS(
        L.erase(0, 5),
        std::out_of_range
    );

    CHECK(L.size() == 3);
    CHECK(L.front() == 10);
    CHECK(L.back() == 30);
}


TEST_CASE("LinkedList growth retains valid contents after allocation failure")
{
    LinkedList list;
    list.append(10);
    list.append(20);

    // Allow one new node, then fail the following allocation.
    allocations_before_failure = 1;
    REQUIRE_THROWS_AS(list.resize(5), std::bad_alloc);

    // resize provides the basic guarantee: existing nodes and any completed
    // append remain valid, and the list can still be used.
    CHECK(list.size() == 3);
    CHECK(list[0] == 10);
    CHECK(list[1] == 20);
    CHECK(list[2] == 0);

    list.append(30);
    CHECK(list.back() == 30);
}
