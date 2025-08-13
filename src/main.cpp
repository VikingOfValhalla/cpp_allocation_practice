
#include <iostream>
#include <vector>
#include <string>
#include <memory>
#include <new> // For placement new
#include <cstring>

/*
 * This builds on your example — we’ll test reserve, resize, and emplace_back.
 */

static int s_AllocationCount = 0;

void *operator new(size_t size)
{
    std::cout << "[new] Allocated " << size << " bytes\n";
    s_AllocationCount++;
    return malloc(size);
}

void operator delete(void *memory, size_t size) noexcept
{
    std::cout << "[delete] Freed " << size << " bytes\n";
    free(memory);
}

void allocation_example_one()
{
    std::cout << "--- std::vector<int> ---\n";
    std::vector<int> v;
    v.push_back(1);
    v.push_back(2);
    v.push_back(3); // Will reallocate if capacity is exceeded

    std::cout << "\n--- Reserving capacity ---\n";
    std::vector<int> v2;
    v2.reserve(10); // One allocation here
    for (int i = 0; i < 10; ++i)
        v2.push_back(i); // No reallocation until > 10 elements

    std::cout << "\n--- Strings ---\n";
    std::string s = "Hello";
    s += ", World!"; // Will allocate if small-string-optimization runs out

    std::cout << "\nTotal allocations: " << s_AllocationCount << "\n";
}

/**
 * Using a custom allocator to control allocations
 */
template <typename T>
struct CountingAllocator
{
    using value_type = T;
    CountingAllocator() = default;
    template <typename U>
    CountingAllocator(const CountingAllocator<U> &) {}

    T *allocate(std::size_t n)
    {
        s_AllocationCount++;
        std::cout << "[alloc] " << n * sizeof(T) << " bytes\n";
        return static_cast<T *>(::operator new(n * sizeof(T)));
    }
    void deallocate(T *p, std::size_t n) noexcept
    {
        std::cout << "[dealloc] " << n * sizeof(T) << " bytes\n";
        ::operator delete(p);
    }
};

void allocation_example_two()
{
    std::vector<int, CountingAllocator<int>> v;
    v.reserve(5);
    for (int i = 0; i < 5; ++i)
        v.push_back(i);

    std::cout << "Total allocations: " << s_AllocationCount << "\n";
}

/**
 * Placement new (constructing objects in pre-allocated memory)
 */

struct MyObject
{
    int a;
    double b;
    MyObject(int x, double y) : a(x), b(y)
    {
        std::cout << "MyObject constructed\n";
    }
    ~MyObject()
    {
        std::cout << "MyObject destroyed\n";
    }
};

void allocation_example_three()
{
    alignas(MyObject) char buffer[sizeof(MyObject)];
    std::cout << "Buffer allocated on stack, size: " << sizeof(buffer) << "\n";

    MyObject *obj = new (buffer) MyObject(42, 3.14); // Placement new
    std::cout << obj->a << ", " << obj->b << "\n";

    obj->~MyObject(); // Manually call destructor
}

/**
 * Raw dynamic arrays
 */

void allocation_example_four()
{
    int *arr = new int[5]; // Allocates contiguous memory for 5 ints
    for (int i = 0; i < 5; ++i)
        arr[i] = i * 2;

    for (int i = 0; i < 5; ++i)
        std::cout << arr[i] << " ";
    std::cout << "\n";

    delete[] arr; // Must use delete[] for arrays
}

/**
 * Smart pointers and allocation behavior
 */
struct MyData
{
    int x;
    MyData(int v) : x(v) { std::cout << "MyData constructed\n"; }
    ~MyData() { std::cout << "MyData destroyed\n"; }
};

void allocation_example_five()
{
    auto uniquePtr = std::make_unique<MyData>(42);
    auto sharedPtr = std::make_shared<MyData>(99);
}

int main()
{
    allocation_example_one();
    allocation_example_two();
    allocation_example_three();
    allocation_example_four();
    allocation_example_five();
}

// #include <iostream>
// #include <vector>

// static int s_AllocationCount = 0;

// void *operator new(size_t size)
// {
//     std::cout << "Allocated " << size << "bytes\n";
//     s_AllocationCount++;
//     return malloc(size);
// }

// int main()
// {
//     std::cout << "Hello, World!" << std::endl;
//     std::vector test_vector = {0, 1, 2};
//     test_vector.push_back(5);

//     std::vector<int> test_vector2;
//     test_vector2.reserve(2);

//     std::cout << s_AllocationCount << " allocations\n";
//     return 0;
// }
