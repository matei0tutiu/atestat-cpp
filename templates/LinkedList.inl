
#ifndef LINKEDLIST_HPP
#include "LinkedList.hpp"
#endif

#include <iostream>

//* ------------------------------ Constructor (Node) ------------------------------------------

template <GameValueType T>
LinkedList<T>::LinkedList::LLNode::LLNode(const T &Data, LLNode *Next, LLNode *Prev) : data(Data), next(Next), prev(Prev) {}

//* ---------------------- Default Constructor and Destructor (Linked List) --------------------

template <GameValueType T>
LinkedList<T>::LinkedList() : _head(nullptr), _tail(nullptr), _size(0) {}

template <GameValueType T>
LinkedList<T>::~LinkedList() { Clear(); }

//* ---------------------------- Copy Constructor and Operator ---------------------------------

template <GameValueType T>
LinkedList<T>::LinkedList(const LinkedList<T> &other)
{
    SetEmpty();

    LLNode *current = other._head;

    while (current != nullptr)
    {
        AddAtTail(current->data);
        current = current->next;
    }
}

template <GameValueType T>
LinkedList<T> &LinkedList<T>::operator=(const LinkedList<T> &other)
{
    if (this == &other)
        return *this;

    Clear();

    LLNode *current = other._head;

    while (current != nullptr)
    {
        AddAtTail(current->data);
        current = current->next;
    }

    return *this;
}

//* ----------------------------------- Move constructor and operator --------------------------

template <GameValueType T>
LinkedList<T>::LinkedList(LinkedList &&other)
{
    SetEmpty();
    _head = other._head;
    _tail = other._tail;
    _size = other._size;

    other.SetEmpty();
}

template <GameValueType T>
LinkedList<T> &LinkedList<T>::operator=(LinkedList &&other)
{
    if (this == &other)
        return *this;

    Clear();

    _head = other._head;
    _tail = other._tail;
    _size = other._size;

    other.SetEmpty();

    return *this;
}

//*-------------------------------- Getters ----------------------------------------------------

template <GameValueType T>
size_t LinkedList<T>::GetSize() const
{
    return _size;
}

template <GameValueType T>
T &LinkedList<T>::GetHead() const { return _head->data; }

template <GameValueType T>
T &LinkedList<T>::GetTail() const { return _tail->data; }

//* ---------------------------- Adding ------------------------------------------------------

template <GameValueType T>
void LinkedList<T>::AddAtHead(const T &data)
{
    LLNode *newNode = new LLNode(data, _head, nullptr);

    if (_head != nullptr)
        _head->prev = newNode;
    else
        _tail = newNode;

    _head = newNode;
    ++_size;
}

template <GameValueType T>
void LinkedList<T>::AddAtTail(const T &data)
{
    LLNode *newNode = new LLNode(data, nullptr, _tail);

    if (_tail != nullptr)
        _tail->next = newNode;
    else
        _head = newNode;

    _tail = newNode;
    ++_size;
}

//* ---------------------------------------- Removing ----------------------------------------

template <GameValueType T>
void LinkedList<T>::RemoveHead()
{
    if (_head == nullptr)
        return;

    if (_head->next == nullptr)
    {
        delete _head;
        SetEmpty();
        return;
    }

    LLNode *newHead = _head->next;
    newHead->prev = nullptr;
    delete _head;
    _head = newHead;
    --_size;
}

template <GameValueType T>
void LinkedList<T>::RemoveTail()
{
    if (_tail == nullptr)
        return;

    if (_tail->prev == nullptr)
    {
        delete _tail;
        SetEmpty();
        return;
    }

    LLNode *newTail = _tail->prev;
    newTail->next = nullptr;
    delete _tail;
    _tail = newTail;
    --_size;
}

template <GameValueType T>
void LinkedList<T>::Clear()
{
    while (_head != nullptr)
        RemoveHead();
    SetEmpty();
}

//* --------------------------------- Moving -------------------------------------

template <GameValueType T>
void LinkedList<T>::MoveTailToHead()
{
    if (_head == _tail || _head == nullptr || _tail == nullptr)
        return;

    LLNode *node = _tail;

    _tail = node->prev;
    _tail->next = nullptr;

    node->next = _head;
    node->prev = nullptr;

    _head->prev = node;
    _head = node;
}

template <GameValueType T>
void LinkedList<T>::MoveHeadToTail()
{
    if (_head == _tail || _head == nullptr || _tail == nullptr)
        return;

    LLNode *node = _head;

    _head = node->next;
    _head->prev = nullptr;

    node->next = nullptr;
    node->prev = _tail;

    _tail->next = node;
    _tail = node;
}

template <GameValueType T>
void LinkedList<T>::MoveTailToHead(const T &newData)
{
    MoveTailToHead();
    _head->data = newData;
}

template <GameValueType T>
void LinkedList<T>::MoveHeadToTail(const T &newData)
{
    MoveHeadToTail();
    _tail->data = newData;
}
