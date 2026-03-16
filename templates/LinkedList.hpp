#pragma once
#include <iostream>
#include "concepts.hpp"

template <GameValueType T>
class LinkedList
{
public:
    LinkedList();
    ~LinkedList();

    //* Special Constructors
    LinkedList(const LinkedList<T> &other);
    LinkedList(LinkedList<T> &&other);

    //* Special operators
    LinkedList<T> &operator=(const LinkedList<T> &other);
    LinkedList<T> &operator=(LinkedList<T> &&other);

    size_t GetSize() const;
    T &GetHead() const;
    T &GetTail() const;

    void AddAtHead(const T &data);
    void AddAtTail(const T &data);

    void RemoveHead();
    void RemoveTail();
    void Clear();

    void MoveTailToHead();
    void MoveHeadToTail();
    void MoveTailToHead(const T &newData);
    void MoveHeadToTail(const T &newData);

    inline friend std::ostream &operator<<(std::ostream &os, const LinkedList<T> &list)
    {
        if (list._head == nullptr)
        {
            os << "[]";
            return os;
        }

        LLNode *current = list._head;

        os << "[ head -> ";

        while (current != nullptr)
        {
            os << current->data;

            if (current->next != nullptr)
                os << " <-> ";

            current = current->next;
        }

        os << " <- tail]";

        return os;
    }

private:
    struct LLNode
    {
        T data;
        LLNode *next;
        LLNode *prev;

        LLNode(const T &Data, LLNode *Next, LLNode *Prev);

        friend std::ostream &operator<<(std::ostream &os, const LLNode &node)
        {
            return os << "LLNode< " << node.data << ", " << node.next << ", " << node.prev << " >";
        }
    };

    LLNode *_head, *_tail;
    size_t _size;

    inline void SetEmpty()
    {
        _head = nullptr;
        _tail = nullptr;
        _size = 0;
    }
};

#include "LinkedList.inl"