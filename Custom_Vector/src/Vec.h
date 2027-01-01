#ifndef VEC_H
#define VEC_H

#include <ostream>

class Vec
{
private:
    int cap;
    int len;
    int* mem;

    void swapInt(int &a, int &b);

public:
    Vec(int n);
    ~Vec();

    Vec& operator=(Vec&&) noexcept;
    Vec(Vec&&) noexcept;

    Vec(const Vec&);
    Vec& operator=(const Vec&);
    

    int& operator[](int);
    const int& operator[](int) const;

    int size() const;
    int capacity() const;

    int& get(int);
    const int& get(int) const;

    void pop();
    bool empty() const;

    void reserve(int);
    void resize(int new_len, int value = 0);
    
    void erase(int);
    void erase(int, int);

    void shrink_to_fit();
    void push(int);

    int& first();
    const int& first() const;

    int& last();
    const int& last() const;

    void clear();

    bool linearSearch(int) const;
    // Requires elements sorted in ascending order.
    // Returns the index if found, otherwise -1.
    int binarySearch(int) const;

    long long sum() const;
    double avg() const;

    void reverse();
    void reverse(int, int);
    void rotate(int);

    int* begin ();
    const int* begin() const;

    int* end();
    const int* end() const;
};

std::ostream& operator<<(std::ostream& ostr, const Vec& v);

#endif
