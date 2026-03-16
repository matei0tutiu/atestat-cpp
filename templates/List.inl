#ifndef LIST_hpp
#include "List.hpp"
#endif

#include <iostream>
#include <cassert>

//* ------------------------------- Constructors ----------------------------------------------

template <GameValueType T>
List<T>::List() : _data(nullptr),
                  _size(0),
                  _capacity(0) {}

template <GameValueType T>
List<T>::List(size_t Capacity) : _data(new T[Capacity]),
                                 _size(0),
                                 _capacity(Capacity) {}

template <GameValueType T>
List<T>::~List() { delete[] _data; }

//* ------------------------------- Copying ----------------------------------------------

template <GameValueType T>
List<T>::List(const List<T> &other)
{
    _data = nullptr;
    _size = 0;
    _capacity = 0;

    Resize(other._capacity);

    memcpy(_data, other._data, _size * sizeof(T));

    _size = other._size;
}

template <GameValueType T>
List<T> &List<T>::operator=(const List<T> &other)
{
    if (this == &other)
        return *this;

    delete[] _data;
    _capacity = 0;
    _size = 0;

    Resize(other._capacity);

    memcpy(_data, other._data, _size * sizeof(T));

    _size = other._size;

    return *this;
}

//* ------------------------------ Moving ---------------------------------------------------

template <GameValueType T>
List<T>::List(List<T> &&other)
{
    _capacity = other._capacity;
    _size = other._size;
    _data = other._data;

    other._capacity = 0;
    other._size = 0;
    other._data = nullptr;
}

template <GameValueType T>
List<T> &List<T>::operator=(List<T> &&other)
{
    if (this == &other)
        return *this;

    delete[] _data;

    _capacity = other._capacity;
    _size = other._size;
    _data = other._data;

    other._capacity = 0;
    other._size = 0;
    other._data = nullptr;

    return *this;
}

//* ------------------------------ Getters ----------------------------------------------------

template <GameValueType T>
inline size_t List<T>::GetSize() const { return _size; }

template <GameValueType T>
inline size_t List<T>::GetCapacity() const { return _capacity; }

template <GameValueType T>
T &List<T>::Get(const size_t index) const
{
    assert(index >= _size && "Illegal try to accsess List out of bounds");

    return _data[index];
}

template <GameValueType T>
T &List<T>::operator[](const size_t index) const
{
    assert(index >= _size && "Illegal try to accsess List out of bounds");

    return _data[index];
}

template <GameValueType T>
bool List<T>::IsEmpty() const { return _size == 0; }

template <GameValueType T>
bool List<T>::IsFull() const { return _size == _capacity; }

//* ----------------------------------------------- Resizing ---------------------------------------------

template <GameValueType T>
void List<T>::Resize(const size_t newCapacity)
{
    if (newCapacity <= _capacity)
        return;

    T *newData = new T[newCapacity];

    memcpy(newData, _data, _size * sizeof(T));

    delete[] _data;
    _data = newData;
    _capacity = newCapacity;
}

template <GameValueType T>
void List<T>::Reserve(const size_t delta)
{
    if (delta == 0)
        return;

    Resize(_capacity + delta);
}

template <GameValueType T>
void List<T>::Clear() { _size = 0; }

//* ----------------------------------------- Adding / Removing --------------------------------------

template <GameValueType T>
void List<T>::PushBack(const T &data)
{
    if (_size == _capacity)
    {
        Resize(CalculateResizeAmount());
    }

    _data[_size++] = data;
}

template <GameValueType T>
void List<T>::RemoveAt(const size_t index)
{
    assert(index < _size && "Trying to remove an object outside the bounds of the List");

    --_size;

    if (index == _size)
        return;

    for (size_t i = index; i < _size; i++)
        _data[i] = _data[i + 1];
}

//* ------------------------------------- Others ------------------------------------------------------

template <GameValueType T>
size_t List<T>::Contains(const T &obj) const
    requires std::equality_comparable<T>
{
    size_t res = 0;

    for (size_t i = 0; i < _size; i++)
        if (obj == _data[i])
            res++;

    return res;
}
