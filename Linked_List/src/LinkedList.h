#ifndef LINKEDLIST_H
#define LINKEDLIST_H

#include <ostream>

class LinkedList
{
    private:
    struct Box
    {
        int value;
        Box* nextbox;

        Box(int v, Box* b):
        value(v), nextbox(b)
        {}
    };

    Box* head;
    Box* tail;
    int len;
    void swap(LinkedList& other) noexcept;

    public:
    LinkedList();
    ~LinkedList();
    LinkedList(const LinkedList& other);
    LinkedList& operator = (const LinkedList& other);
    LinkedList(LinkedList&& other) noexcept;
    LinkedList& operator = (LinkedList&& other) noexcept;

    friend std::ostream &operator<<(std::ostream &ostr, const class LinkedList &L);

    int& operator[](int);
    const int& operator[](int) const;

    int size() const;
    bool empty() const;

    int& front();
    const int& front() const;

    int& back();
    const int& back() const;

    void append(int);
    void prepend(int);
    void insert(int index, int value);

    int pop_front();
    int pop_back();

    bool contains(int value) const;
    void reverse() noexcept;

    void clear();
    void resize(int);
    void erase(int);
    void erase(int, int);

};

#endif
