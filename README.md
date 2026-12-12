# Linear Containers Library

[![C++ CI](https://github.com/roslindesiredziele-hash/Custom-Linear-Containers/actions/workflows/ci.yml/badge.svg?branch=improve%2Fcode-quality)](https://github.com/roslindesiredziele-hash/Custom-Linear-Containers/actions/workflows/ci.yml)
![C++17](https://img.shields.io/badge/C%2B%2B-17-blue)
![CMake](https://img.shields.io/badge/CMake-3.20%2B-blue)
![Platforms](https://img.shields.io/badge/Platforms-Windows%20%7C%20Linux-green)
![License: MIT](https://img.shields.io/badge/License-MIT-yellow.svgcom/roslindesiredziele-hash/Custom-Linear-Containers/blob/improve/code-quality/LICENSE)

A collection of custom linear data structures implemented from scratch in **C++17**.

This project explores manual memory management, dynamic allocation, value semantics, move semantics, exception safety, algorithmic complexity, and automated testing.

The library contains two fundamental data structures:

- **Vec:** A dynamically allocated array inspired by `std::vector`.
- **LinkedList:** A singly linked list using head and tail pointers.

The goal is not to replace the C++ Standard Library, but to understand the internal mechanisms, design decisions, and performance trade-offs behind fundamental containers.

The project emphasizes:

- Correctness and memory safety.
- Clear ownership semantics.
- Efficient data structure operations.
- Exception handling and exception safety.
- Reproducible builds.
- Automated testing.
- Cross-platform compatibility.

---

## 1. Features

### 1.1 Vec: Dynamic Array

`Vec` is an integer-based dynamic array that manages contiguous storage using manual memory allocation.

**Key features:**

- Dynamic contiguous memory allocation.
- Automatic geometric capacity growth.
- Amortized O(1) insertion at the end.
- O(1) indexed element access.
- Deep-copy semantics.
- Move semantics.
- Rule of Five implementation.
- Bounds-checked element access.
- Pointer-based iteration.
- Range-based `for` loop support.
- Linear and binary search.
- Reversal and rotation algorithms.
- Sum and average calculations.

#### Supported Operations

```cpp
// Capacity and size
size()
capacity()
empty()
resize()
clear()

// Element insertion and removal
push()
pop()
erase(index)
erase(first, last)

// Element access
operator[]
get(index)
first()
last()

// Searching
linearSearch()
binarySearch()

// Algorithms
reverse()
reverse(first, last)
rotate()
sum()
avg()

// Iteration
begin()
end()
```

#### Capacity Management

`Vec` uses geometric capacity growth.

When the allocated capacity is exhausted, the container doubles its capacity before inserting another element.

```cpp
if (len == cap)
{
    resize(2 * cap);
}
```

This strategy provides **amortized O(1) insertion** at the end.

Individual insertions requiring reallocation take O(n).

#### Important API Difference

Unlike `std::vector::resize()`, the current implementation of `Vec::resize()` modifies the allocated capacity rather than directly setting the logical number of elements.

Its behavior is:

- Increasing capacity preserves existing elements.
- Decreasing capacity may truncate elements.
- Requesting zero capacity retains a minimum capacity of one.
- Negative capacities throw `std::invalid_argument`.
- Requesting the existing capacity does not reallocate storage.

These semantics are intentional in the current implementation and are documented further in the API Behavior section.

---

### 1.2 LinkedList: Singly Linked List

`LinkedList` is an integer-based singly linked list.

Each node stores an integer value and a pointer to the next node.

The container maintains:

- `head`: Pointer to the first node.
- `tail`: Pointer to the last node.
- `len`: Number of elements.

**Key features:**

- Dynamic node allocation.
- O(1) insertion at the beginning.
- O(1) insertion at the end.
- Constant-time front and back access.
- Deep-copy semantics.
- Move semantics.
- Rule of Five implementation.
- Exception-safe copy construction.
- Copy-and-swap assignment.
- Dynamic resizing.
- Single-element deletion.
- Inclusive range deletion.
- Bounds-checked indexed access.

#### Supported Operations

```cpp
// Size and state
size()
empty()

// Insertion
append()
prepend()

// Removal
erase(index)
erase(first, last)
clear()

// Resizing
resize()

// Element access
operator[]
front()
back()
```

#### Exception-Safe Copying

The copy constructor creates independent nodes.

If memory allocation fails during construction, previously allocated nodes are released before the exception is propagated.

Copy assignment uses the **copy-and-swap idiom**:

1. Create a temporary copy of the source.
2. Swap the temporary object's resources with the destination.
3. Allow the temporary object's destructor to release the destination's previous nodes.

This provides the strong exception guarantee for copy assignment.

#### Efficient Deletion

Range deletion removes consecutive nodes in a single traversal.

Shrinking the list through `resize()` also avoids repeatedly traversing the entire list to delete the last node.

Both operations have O(n) time complexity.

---

## 2. Complexity Analysis

The following table describes the asymptotic time complexity of the current implementations.

Here, `n` represents the number of elements. For operations that grow a container, complexity also depends on the number of elements added.

| Operation | Vec | LinkedList |
|---|---|---|
| Indexed access | O(1) | O(n) |
| Front access | O(1) | O(1) |
| Back access | O(1) | O(1) |
| Append | O(1) amortized | O(1) |
| Prepend | Not implemented | O(1) |
| Single-element erase | O(n) | O(n) |
| Range erase | O(n) | O(n) |
| Resize | O(n) | O(n) |
| Clear | O(1) | O(n) |
| Copy construction | O(n) | O(n) |
| Copy assignment | O(n) | O(n) |
| Move construction | O(1) | O(1) |
| Move assignment | O(1) | O(n) |
| Linear search | O(n) | Not implemented |
| Binary search | O(log n) | Not implemented |
| Reverse | O(n) | Not implemented |
| Rotate | O(n) | Not implemented |
| Sum | O(n) | Not implemented |
| Average | O(n) | Not implemented |

### Complexity Notes

**Vec:**

- Indexed access is O(1) because elements are stored contiguously.
- `push()` is O(1) amortized, but O(n) when reallocation occurs.
- `pop()` is O(1).
- `clear()` resets the logical size without deallocating storage.
- `resize()` requires O(n) copying when capacity changes.
- `resize()` is O(1) when the requested capacity equals the current capacity.
- `binarySearch()` requires elements sorted in ascending order.

**LinkedList:**

- `append()` is O(1) because the container maintains a tail pointer.
- `prepend()` is O(1) because insertion only updates the head pointer.
- Indexed access is O(n) because nodes must be traversed.
- Single-element deletion is O(n) in the general case.
- Range deletion is O(n).
- Shrinking through `resize()` is O(n).
- Growing through `resize()` takes O(k), where `k` is the number of appended nodes.
- Move assignment is O(n) in the destination's original size because its existing nodes must be deleted.

---

## 3. API Behavior and Edge Cases

The following tables document the behavior of both containers under boundary conditions, invalid operations, and special cases.

These behaviors reflect the current implementations.

### 3.1 Vec

| Operation | Edge Case | Expected Behavior |
|---|---|---|
| `Vec(n)` | Negative capacity | Throws `std::invalid_argument` |
| `Vec(0)` | Zero initial capacity | Creates an empty vector with capacity 1 |
| `push(value)` | Capacity exhausted | Doubles capacity before insertion |
| `push(value)` | Moved-from vector | Allocates storage and inserts successfully |
| `pop()` | Empty vector | No operation |
| `resize(n)` | Negative capacity | Throws `std::invalid_argument` |
| `resize(0)` | Zero requested capacity | Sets capacity to 1 and retains at most one element |
| `resize(n)` | Requested capacity unchanged | Preserves existing storage |
| `resize(n)` | Capacity smaller than size | Truncates elements beyond the new capacity |
| `resize(n)` | Capacity increased | Preserves existing elements |
| `erase(index)` | Invalid index | Throws `std::out_of_range` |
| `erase(first, last)` | Reversed indices | Swaps indices before deletion |
| `erase(first, last)` | Invalid range | Throws `std::out_of_range` |
| `operator[]` | Invalid index | Throws `std::out_of_range` |
| `get(index)` | Invalid index | Throws `std::out_of_range` |
| `first()` | Empty vector | Throws `std::out_of_range` |
| `last()` | Empty vector | Throws `std::out_of_range` |
| `clear()` | Nonempty vector | Sets size to zero; retains allocated capacity |
| `linearSearch(x)` | Element absent | Returns `false` |
| `binarySearch(x)` | Element absent in sorted input | Returns `-1` |
| `binarySearch(x)` | Unsorted input | Result is not guaranteed |
| `sum()` | Empty vector | Returns `0` |
| `avg()` | Empty vector | Returns `0.0` |
| `reverse()` | Empty or single-element vector | No change |
| `reverse(first, last)` | Invalid range | Throws `std::out_of_range` |
| `rotate(n)` | Empty vector | No operation |
| `rotate(n)` | Negative rotation | Rotates left |
| `rotate(n)` | Multiple of vector size | No change |
| Copy construction | Copying an existing vector | Creates independent storage |
| Copy assignment | Self-assignment | Preserves existing contents |
| Move construction | Moving an existing vector | Transfers ownership; source becomes empty |
| Move assignment | Self-move assignment | Preserves existing contents |

#### Vec Resizing Example

```cpp
Vec v(5);

v.push(10);
v.push(20);
v.push(30);

v.resize(2);
```

After resizing:

```text
size = 2
capacity = 2
elements = [10; 20]
```

Unlike `std::vector`, reducing capacity below the current number of elements truncates the container.

---

### 3.2 LinkedList

| Operation | Edge Case | Expected Behavior |
|---|---|---|
| Default constructor | Empty initialization | Head and tail are null; size is zero |
| `append(value)` | Empty list | Creates first node and updates head and tail |
| `prepend(value)` | Empty list | Creates first node and updates head and tail |
| `front()` | Empty list | Throws `std::logic_error` |
| `back()` | Empty list | Throws `std::logic_error` |
| `operator[]` | Invalid index | Throws `std::out_of_range` |
| `resize(n)` | Negative size | Throws `std::invalid_argument` |
| `resize(0)` | Nonempty list | Deletes all nodes and resets head and tail |
| `resize(n)` | Requested size unchanged | No operation |
| `resize(n)` | Requested size increased | Appends zero-initialized elements |
| `resize(n)` | Requested size decreased | Deletes excess nodes and updates tail |
| `erase(index)` | Invalid index | Throws `std::out_of_range` |
| `erase(0)` | Single-element list | Deletes node and resets head and tail |
| `erase(first, last)` | Reversed indices | Swaps indices before deletion |
| `erase(first, last)` | Invalid range | Throws `std::out_of_range` |
| `erase(first, last)` | Entire list selected | Deletes all nodes |
| `erase(first, last)` | Range includes tail | Updates tail to last remaining node |
| `clear()` | Empty list | No operation |
| `clear()` | Nonempty list | Deletes all nodes and resets internal state |
| Copy constructor | Empty or nonempty source | Creates an independent copy |
| Copy assignment | Self-assignment | Preserves existing contents |
| Copy assignment | Allocation failure | Destination remains unchanged |
| Move constructor | Moving a list | Transfers ownership; source becomes empty |
| Move assignment | Nonempty destination | Releases old nodes and transfers ownership |
| Moved-from list | Subsequent insertion | Remains valid and reusable |

#### Inclusive Range Deletion

`LinkedList::erase(first, last)` uses inclusive indices.

For example:

```cpp
LinkedList list;

for (int i = 1; i <= 5; i++)
{
    list.append(i);
}

list.erase(1, 3);
```

The resulting list contains:

```text
[1; 5]
```

Both indices 1 and 3 are included in the deletion.

Reversed indices are also accepted:

```cpp
list.erase(3, 1);
```

This is equivalent to deleting the range from index 1 through index 3, provided both indices are valid.

---

### 3.3 Exception Safety and Ownership Guarantees

| Operation | Guarantee |
|---|---|
| `Vec` copy construction | Independent allocation and deep copy |
| `Vec` copy assignment | Strong exception guarantee |
| `Vec` move construction | No-throw ownership transfer |
| `Vec` move assignment | No-throw ownership transfer |
| `Vec::resize()` | Strong exception guarantee |
| `LinkedList` copy construction | Cleans up partially allocated nodes on failure |
| `LinkedList` copy assignment | Strong exception guarantee through copy-and-swap |
| `LinkedList` move construction | No-throw ownership transfer |
| `LinkedList` move assignment | No-throw ownership transfer |
| `LinkedList::resize()` growth | Basic exception guarantee |
| `LinkedList::resize()` shrinking | No dynamic allocation required |

The exception-safety guarantees are based on implementation review.

Allocation-failure scenarios have not yet been tested through deliberate fault injection.

---

## 4. Memory Management and Rule of Five

Both containers implement the Rule of Five.

```cpp
~Container();

Container(const Container&);
Container& operator=(const Container&);

Container(Container&&) noexcept;
Container& operator=(Container&&) noexcept;
```

### Deep Copy Semantics

Copy operations create independent storage.

For example:

```cpp
Vec original(2);

original.push(10);
original.push(20);

Vec copy(original);

original[0] = 99;
```

The copied vector still contains:

```text
[10; 20]
```

Changes to the original do not affect the copy.

### Move Semantics

Move operations transfer ownership of dynamically allocated resources.

After a move:

- The destination owns the transferred resources.
- The source becomes empty.
- The source remains valid.
- The source can be reused.

This avoids unnecessary deep copying when ownership can be transferred.

### LinkedList Copy-and-Swap

Copy assignment uses a temporary object:

```cpp
LinkedList& LinkedList::operator=(const LinkedList& other)
{
    if (this == &other)
    {
        return *this;
    }

    LinkedList temp(other);
    swap(temp);

    return *this;
}
```

If temporary construction fails, the destination remains unchanged.

When construction succeeds, the resources are exchanged without allocating additional memory.

---

## 5. Project Structure

```text
Custom-Linear-Containers/
├── .github/
│   └── workflows/
│       └── ci.yml
├── Custom_Vector/
│   ├── src/
│   │   ├── Vec.h
│   │   └── Vec.cpp
│   └── tests/
│       └── Vec_TDD.cpp
├── Linked_List/
│   ├── src/
│   │   ├── LinkedList.h
│   │   └── LinkedList.cpp
│   └── tests/
│       └── LinkedList_TDD.cpp
├── external/
│   └── catch.hpp
├── CMakeLists.txt
├── .gitignore
├── LICENSE
└── README.md
```

The repository also contains Visual Studio project files used during development.

Generated CMake build directories are excluded from version control.

---

## 6. Build Instructions

### Requirements

- C++17-compatible compiler.
- CMake 3.20 or newer.
- A supported build environment.

The project has been successfully built and tested using:

- MSVC on Windows.
- The default C++ toolchain on Ubuntu GitHub Actions runners.

Catch2 is included in the repository.

### Clone the Repository

```bash
git clone https://github.com/roslindesiredziele-hash/Custom-Linear-Containers.git

cd Custom-Linear-Containers
```

### Configure CMake

```bash
cmake -S . -B build
```

### Debug Build

```bash
cmake --build build --config Debug
```

### Release Build

```bash
cmake --build build --config Release
```

The `--config` option selects the build configuration for multi-configuration generators such as Visual Studio.

For single-configuration generators, the build type can be selected during configuration:

```bash
cmake -S . -B build-release -DCMAKE_BUILD_TYPE=Release

cmake --build build-release
```

---

## 7. Testing

The project uses Catch2 for unit testing and CTest for test execution.

### Run Debug Tests

```bash
ctest --test-dir build -C Debug --output-on-failure
```

### Run Release Tests

```bash
ctest --test-dir build -C Release --output-on-failure
```

### Run Individual Test Suites

On Windows with a Visual Studio Debug build:

```bash
./build/Debug/Vec_TDD.exe

./build/Debug/LinkedList_TDD.exe
```

On Linux with a typical single-configuration generator:

```bash
./build/Vec_TDD

./build/LinkedList_TDD
```

### Latest Verified Test Results

The following results were obtained after the code-quality improvements.

| Component | Test Cases | Assertions | Status |
|---|---:|---:|---|
| Vec | 51 | 146 | Passed |
| LinkedList | 27 | 95 | Passed |
| **Total** | **78** | **241** | **Passed** |

CTest results:

```text
100% tests passed, 0 tests failed out of 2
```

Both Debug and Release configurations passed locally.

---

## 8. AddressSanitizer Verification

The project was tested locally using MSVC AddressSanitizer on Windows.

AddressSanitizer helps detect memory errors such as:

- Heap buffer overflows.
- Use-after-free.
- Double-free.
- Invalid memory accesses.

### Configure an AddressSanitizer Build

For MSVC, the following configuration was used:

```bash
cmake -S . -B build-asan -G "Visual Studio 18 2026" -A x64 -DCMAKE_CXX_FLAGS="/fsanitize=address"
```

When running this command from Git Bash, automatic path conversion may interfere with the `/fsanitize=address` argument.

In that environment, use:

```bash
MSYS_NO_PATHCONV=1 cmake -S . -B build-asan -G "Visual Studio 18 2026" -A x64 -DCMAKE_CXX_FLAGS="/fsanitize=address"
```

Build:

```bash
cmake --build build-asan --config Debug
```

Run tests:

```bash
ctest --test-dir build-asan -C Debug --output-on-failure
```

The AddressSanitizer runtime must be available to the test executables.

### Verification Results

Both container test suites passed under AddressSanitizer without reported memory errors in the tested scenarios.

Passing sanitizer tests does not guarantee the absence of all possible memory errors.

---

## 9. Continuous Integration

The repository uses GitHub Actions for automated builds and testing.

Workflow configuration:

```text
.github/workflows/ci.yml
```

### CI Platforms

The workflow runs on:

- `windows-latest`
- `ubuntu-latest`

### CI Pipeline

Each environment performs:

1. Repository checkout.
2. CMake configuration.
3. Debug compilation.
4. CTest execution.
5. Release compilation.

The workflow runs on pushes to configured branches and pull requests targeting the main development branches.

### Latest Verification

The `improve/code-quality` branch successfully completed both Windows and Ubuntu jobs.

The workflow verified compilation and test execution on both operating systems.

**Note:** AddressSanitizer verification was performed locally and is not currently part of the GitHub Actions workflow.

---

## 10. Usage Examples

### Vec: Dynamic Array

```cpp
#include "Vec.h"
#include <iostream>

int main()
{
    Vec numbers(2);

    numbers.push(10);
    numbers.push(20);
    numbers.push(30);

    std::cout << numbers << '\n';

    return 0;
}
```

Output:

```text
[10; 20; 30]
```

### Vec: Erasing an Element

```cpp
Vec values(5);

values.push(10);
values.push(20);
values.push(30);

values.erase(1);
```

Result:

```text
[10; 30]
```

### Vec: Erasing a Range

```cpp
Vec values(6);

for (int i = 1; i <= 6; i++)
{
    values.push(i);
}

values.erase(1, 3);
```

Result:

```text
[1; 5; 6]
```

### Vec: Range-Based Iteration

```cpp
Vec values(4);

values.push(1);
values.push(2);
values.push(3);
values.push(4);

for (int value : values)
{
    std::cout << value << '\n';
}
```

### LinkedList: Basic Operations

```cpp
#include "LinkedList.h"
#include <iostream>

int main()
{
    LinkedList list;

    list.append(10);
    list.append(20);
    list.prepend(5);

    std::cout << list.front() << '\n';
    std::cout << list.back() << '\n';

    return 0;
}
```

Output:

```text
5
20
```

### LinkedList: Resizing

```cpp
LinkedList list;

list.append(10);
list.append(20);

list.resize(4);
```

The list now contains:

```text
[10; 20; 0; 0]
```

New elements are initialized to zero.

---

## 11. Test Coverage Highlights

### Vec

The test suite covers:

- Constructor validation.
- Negative capacity handling.
- Deep-copy construction.
- Copy assignment.
- Self-copy assignment.
- Move construction.
- Move assignment.
- Self-move assignment.
- Moved-from object reuse.
- Capacity growth.
- Capacity reduction.
- Bounds checking.
- Single-element deletion.
- Range deletion.
- Reversed deletion indices.
- Linear search.
- Binary search.
- Reversal.
- Rotation.
- Sum and average.
- Const element access.
- Range-based iteration.
- Empty-container behavior.

### LinkedList

The test suite covers:

- Default construction.
- Deep-copy construction.
- Copy assignment.
- Self-assignment.
- Move construction.
- Move assignment.
- Copying empty lists.
- Copying moved-from lists.
- Reusing moved-from lists.
- Append and prepend.
- Front and back access.
- Bounds checking.
- Resizing to larger and smaller sizes.
- Resizing to zero.
- Shrinking to one element.
- Single-element deletion.
- Range deletion.
- Full-list deletion.
- Tail-pointer updates.
- Reversed range indices.
- Invalid operations.

### Testing Limitations

The current tests do not deliberately simulate memory allocation failures.

Exception-safety guarantees are supported by implementation review, but fault-injection testing remains a possible future improvement.

---

## 12. Current Limitations

This project is intended for educational and experimental purposes.

It is not a drop-in replacement for standard C++ containers.

Current limitations include:

- Both containers store only `int` values.
- `Vec::resize()` uses custom capacity-management semantics.
- `Vec` does not implement the complete `std::vector` API.
- `LinkedList` does not provide iterators.
- Neither container supports custom allocators.
- `LinkedList` indexed access requires linear traversal.
- Binary search requires sorted input.
- The containers have not undergone exhaustive fuzz testing.
- Allocation-failure scenarios have not been tested through fault injection.

---

## 13. Future Improvements

### Vec

- Introduce generic `Vec<T>` support.
- Separate `reserve()` and STL-compatible `resize()`.
- Add insertion operations.
- Implement `shrink_to_fit()`.
- Improve iterator compatibility.
- Explore allocator support.

### LinkedList

- Introduce generic `LinkedList<T>` support.
- Add insertion operations.
- Implement forward iterators.
- Add additional list algorithms.
- Expand exception-safety testing.
- Introduce property-based testing.

### Testing and Infrastructure

- Add AddressSanitizer to CI.
- Add UndefinedBehaviorSanitizer on supported platforms.
- Expand compiler coverage.
- Add controlled allocation-failure tests.
- Add automated performance benchmarks.

---

## 14. Technologies

- **Language:** C++17
- **Build system:** CMake
- **Unit testing:** Catch2
- **Test execution:** CTest
- **Continuous integration:** GitHub Actions
- **Memory debugging:** MSVC AddressSanitizer
- **Supported CI platforms:** Windows and Ubuntu

---

## License

This project is licensed under the [MIT License](LICENSE).

See the [LICENSE](LICENSE) file for the complete terms.

---

## Author

**Desire Roslin Dziele**  
Computer Science Student  
University of Łódź

> Understanding how software works internally is the best way to build software that lasts.
