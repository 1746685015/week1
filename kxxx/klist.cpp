#include "klist.h"
#include <stdexcept>

KList::Node::Node(int v, Node* n) : value(v), next(n) {}
KList::Iterator::Iterator() : node_(nullptr) {}
KList::Iterator::Iterator(Node* node) : node_(node) {}
KList::Iterator::reference KList::Iterator::operator*() const { return node_->value; }
KList::Iterator::pointer KList::Iterator::operator->() const { return &node_->value; }
KList::Iterator& KList::Iterator::operator++() { node_ = node_->next; return *this; }
KList::Iterator KList::Iterator::operator++(int) { Iterator old(*this); ++(*this); return old; }
bool KList::Iterator::operator==(const Iterator& other) const { return node_ == other.node_; }
bool KList::Iterator::operator!=(const Iterator& other) const { return !(*this == other); }

KList::KList() : head_(nullptr), size_(0) {}
KList::KList(const KList& other) : head_(nullptr), size_(0) {
    Node** tail = &head_;
    try {
        for (Node* current = other.head_; current; current = current->next) {
            *tail = new Node(current->value, nullptr);
            tail = &((*tail)->next);
            ++size_;
        }
    } catch (...) {
        clear();
        throw;
    }
}
KList& KList::operator=(const KList& other) {
    if (this != &other) {
        KList copy(other);
        Node* oldHead = head_;
        head_ = copy.head_;
        copy.head_ = oldHead;
        std::size_t oldSize = size_;
        size_ = copy.size_;
        copy.size_ = oldSize;
    }
    return *this;
}
KList::~KList() { clear(); }
void KList::clear() {
    // Release every node, including partially copied lists after allocation failure.
    while (head_) {
        Node* next = head_->next;
        delete head_;
        head_ = next;
    }
    size_ = 0;
}
void KList::push_front(int value) { head_ = new Node(value, head_); ++size_; }
void KList::pop_front() {
    if (empty()) throw std::out_of_range("pop_front on empty KList");
    // Only iterators referring to the removed node are invalidated.
    Node* oldHead = head_;
    head_ = head_->next;
    delete oldHead;
    --size_;
}
std::size_t KList::size() const { return size_; }
bool KList::empty() const { return size_ == 0; }
KList::Iterator KList::begin() { return Iterator(head_); }
KList::Iterator KList::end() { return Iterator(nullptr); }
