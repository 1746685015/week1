#ifndef KLIST_H
#define KLIST_H

#include <cstddef>
#include <iterator>

class KList {
private:
    struct Node {
        int value;
        Node* next;
        Node(int value, Node* next);
    };

public:
    class Iterator {
    public:
        typedef std::forward_iterator_tag iterator_category;
        typedef int value_type;
        typedef std::ptrdiff_t difference_type;
        typedef int* pointer;
        typedef int& reference;

        Iterator();
        reference operator*() const;
        pointer operator->() const;
        Iterator& operator++();
        Iterator operator++(int);
        bool operator==(const Iterator& other) const;
        bool operator!=(const Iterator& other) const;

    private:
        explicit Iterator(Node* node);
        Node* node_;
        friend class KList;
    };

    KList();
    KList(const KList& other);
    KList& operator=(const KList& other);
    ~KList();
    void push_front(int value);
    void pop_front();
    std::size_t size() const;
    bool empty() const;
    Iterator begin();
    Iterator end();

private:
    Node* head_;
    std::size_t size_;
    void clear();
};

#endif
