#include "LinkedList.h"

#include <stdexcept>
#include <utility>

LinkedList::LinkedList():
 head(nullptr), tail(nullptr), len(0)
 {

 }

 LinkedList::~LinkedList()
 {
    clear();
 }

 LinkedList::LinkedList(const LinkedList& other):
    head(nullptr),
    tail(nullptr),
    len(0)
{
    try
    {
        Box* ptr = other.head;

        while(ptr)
        {
            append(ptr->value);
            ptr = ptr->nextbox;
        }
    }
    catch(...)
    {
        clear();
        throw;
    }
}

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

LinkedList::LinkedList(LinkedList&& other) noexcept:
      head(other.head),
      tail(other.tail),
      len(other.len)
{
    other.head = nullptr;
    other.tail = nullptr;
    other.len = 0;
}

LinkedList& LinkedList::operator=(LinkedList&& other) noexcept
{
    if(this == &other)
    {
        return *this;
    }

    clear();

    head = other.head;
    tail = other.tail;
    len = other.len;

    other.head = nullptr;
    other.tail = nullptr;
    other.len = 0;

    return *this;
}

std::ostream& operator<< (std::ostream &ostr, const class LinkedList &L)
{
    const LinkedList::Box * ptr = L.head;
    ostr << " [ ";
    
    for(int i = 0; i < L.len; i++)
    {
        ostr << ptr -> value;
        if(i != L.len - 1)
            ostr << "; ";
        ptr = ptr->nextbox;
    }

    ostr << "]";

    return ostr;
}

int& LinkedList::operator[](int index)
{
    if(index < 0 || index >= len)
    {
        throw std::out_of_range("Index out of range");
    }

    Box* ptr = head;

    for(int i = 0; i < index; i++)
    {
        ptr = ptr -> nextbox;
    }
    
    return ptr->value;
}

const int& LinkedList::operator[](int index) const
{
    if(index < 0 || index >= len)
    {
        throw std::out_of_range("Index out of range");
    }

    const Box* ptr = head;

    for(int i = 0; i < index; i++)
    {
        ptr = ptr -> nextbox;
    }
    
    return ptr->value;
}

int LinkedList::size() const
{
    return len;
}

bool LinkedList::empty() const
{
    return len == 0;
}

int& LinkedList::front()
{
    if(empty())
    {
        throw std::logic_error("List is empty");
    }

    return head->value;
}

const int& LinkedList::front() const
{
    if(empty())
    {
        throw std::logic_error("List is empty");
    }

    return head->value;
}

int& LinkedList::back()
{
    if(empty())
    {
        throw std::logic_error("List is empty");
    }

    return tail->value;
}

const int& LinkedList::back() const
{
    if(empty())
    {
        throw std::logic_error(
            "List is empty");
    }

    return tail->value;
}

void LinkedList::append(int v)
{
    if(!len)
    {
        head = tail = new Box(v,nullptr);
    }
    else
    {
        tail = tail -> nextbox = new Box(v,nullptr);
    }

    len++;
}

void LinkedList::prepend(int v)
{
    head = new Box(v, head);

    if(len == 0)
    {
        tail = head;
    }

    len++;
}

void LinkedList::insert(int index, int value)
{
    if (index < 0 || index > len)
    {
        throw std::out_of_range("Insert index out of range");
    }

    if (index == 0)
    {
        prepend(value);
        return;
    }

    if (index == len)
    {
        append(value);
        return;
    }

    Box* previous = head;
    for (int i = 1; i < index; ++i)
    {
        previous = previous->nextbox;
    }

    // Allocate before changing links, so allocation failure leaves the list unchanged.
    Box* inserted = new Box(value, previous->nextbox);
    previous->nextbox = inserted;
    ++len;
}

int LinkedList::pop_front()
{
    if (empty())
    {
        throw std::logic_error("Cannot pop from an empty list");
    }

    Box* removed = head;
    const int value = removed->value;
    head = removed->nextbox;
    delete removed;
    --len;

    if (len == 0)
    {
        tail = nullptr;
    }

    return value;
}

int LinkedList::pop_back()
{
    if (empty())
    {
        throw std::logic_error("Cannot pop from an empty list");
    }

    const int value = tail->value;

    if (head == tail)
    {
        delete tail;
        head = nullptr;
        tail = nullptr;
        len = 0;
        return value;
    }

    Box* previous = head;
    while (previous->nextbox != tail)
    {
        previous = previous->nextbox;
    }

    delete tail;
    tail = previous;
    tail->nextbox = nullptr;
    --len;

    return value;
}

bool LinkedList::contains(int value) const
{
    const Box* current = head;
    while (current)
    {
        if (current->value == value)
        {
            return true;
        }
        current = current->nextbox;
    }

    return false;
}

void LinkedList::reverse() noexcept
{
    Box* previous = nullptr;
    Box* current = head;
    tail = head;

    while (current)
    {
        Box* next = current->nextbox;
        current->nextbox = previous;
        previous = current;
        current = next;
    }

    head = previous;
}

void LinkedList::clear()
{
    Box* ptr = head;

    while(ptr)
    {
        Box* b = ptr -> nextbox;

        delete ptr;
        ptr = b;
    }

    head = nullptr;
    tail = nullptr;
    len = 0;
}

void LinkedList::resize(int newSize)
{
    if (newSize < 0)
    {
        throw std::invalid_argument("Negative size");
    }

    if (newSize == len)
    {
        return;
    }

    // Grow
    while (len < newSize)
    {
        append(0);
    }

    // Shrink to zero
    if (newSize == 0)
    {
        clear();
        return;
    }

    // Shrink to a smaller positive size
    if (newSize < len)
    {
        Box* ptr = head;

        for (int i = 1; i < newSize; i++)
        {
            ptr = ptr->nextbox;
        }

        Box* doomed = ptr->nextbox;

        ptr->nextbox = nullptr;
        tail = ptr;

        while (doomed)
        {
            Box* next = doomed->nextbox;
            delete doomed;
            doomed = next;
        }

        len = newSize;
    }
}
void LinkedList::erase(int index)
{
    if (index < 0 || index >= len)
    {
        throw std::out_of_range("Index out of range");
    }

    if (index == 0)
    {
        Box* doomed = head;

        head = head->nextbox;

        delete doomed;
        len--;

        if (len == 0)
        {
            tail = nullptr;
        }

        return;
    }

    Box* prev = head;

    for (int i = 0; i < index - 1; i++)
    {
        prev = prev->nextbox;
    }

    Box* doomed = prev->nextbox;

    prev->nextbox = doomed->nextbox;

    if (doomed == tail)
    {
        tail = prev;
    }

    delete doomed;
    len--;
}

void LinkedList::erase(int first, int last)
{
    if (first > last)
    {
        std::swap(first, last);
    }

    if (first < 0 || last >= len)
    {
        throw std::out_of_range("Invalid range");
    }

    int count = last - first + 1;

    Box* prev = nullptr;
    Box* current = head;

    // Find the first node to remove
    for (int i = 0; i < first; i++)
    {
        prev = current;
        current = current->nextbox;
    }

    // Delete selected nodes
    for (int i = 0; i < count; i++)
    {
        Box* doomed = current;
        current = current->nextbox;

        delete doomed;
    }

    // Reconnect remaining nodes
    if (prev == nullptr)
    {
        head = current;
    }
    else
    {
        prev->nextbox = current;
    }

    // Update tail if the removed range included it
    if (current == nullptr)
    {
        tail = prev;
    }

    len -= count;
}

void LinkedList::swap(LinkedList& other) noexcept
{
    std::swap(head, other.head);
    std::swap(tail, other.tail);
    std::swap(len, other.len);
}
