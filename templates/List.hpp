#pragma once

#include <iostream>
#include "concepts.hpp"

template <GameValueType T>
class List
{
public:
    List();
    List(size_t Capacity);

    ~List();

    //* Copying
    List(const List<T> &other);
    List<T> &operator=(const List<T> &other);

    //* Moving
    List(List<T> &&other);
    List<T> &operator=(List<T> &&other);

    //* Getters
    size_t GetSize() const;
    size_t GetCapacity() const;
    T &Get(const size_t index) const;
    T &operator[](const size_t index) const;
    bool IsEmpty() const;
    bool IsFull() const;

    void Resize(const size_t newCapacity);
    void Reserve(const size_t delta);
    void Clear();

    void PushBack(const T &data);
    void RemoveAt(const size_t index);

    size_t Contains(const T &obj) const
        requires std::equality_comparable<T>;

    inline friend std::ostream &operator<<(std::ostream &os, const List &list)
    {
        if (list._size == 0)
            return os;

        os << "[ ";

        for (size_t i = 0; i < list._size; i++)
            os << list._data[i] << (i == list._size - 1 ? " ]" : ", ");

        return os;
    }

private:
    T *_data;
    size_t _size, _capacity;

    inline size_t CalculateResizeAmount() const
    {
        return _capacity == 0 ? 1 : (_capacity >= 1024 ? (_capacity * 3) / 2 : 2 * _capacity);
    };
};

#include "List.inl"