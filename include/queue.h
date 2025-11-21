#pragma once
#include <memory_resource>
#include <iterator>
#include <cstddef>
#include <stdexcept>

template <typename T>
class Queue {
private:
    struct Node {
        T value;
        Node* next;
    };

    Node* head = nullptr;
    Node* tail = nullptr;
    std::pmr::polymorphic_allocator<Node> allocator;

public:
    using value_type = T;
    using size_type = std::size_t;
    using reference = T&;
    using const_reference = const T&;

    explicit Queue(std::pmr::memory_resource* mr = std::pmr::get_default_resource())
            : allocator(mr) {}

    ~Queue() {
        while (head) {
            pop();
        }
    }

    void push(const T& value) {
        Node* newNode = allocator.allocate(1);
        allocator.construct(newNode, Node{value, nullptr});

        if (!tail) {
            head = tail = newNode;
        } else {
            tail->next = newNode;
            tail = newNode;
        }
    }

    void pop() {
        if (!head) throw std::out_of_range("Queue is empty");
        Node* temp = head;
        head = head->next;
        if (!head) tail = nullptr;

        allocator.destroy(temp);
        allocator.deallocate(temp, 1); // Память возвращается в ресурс для переиспользования
    }

    T& front() {
        if (!head) throw std::out_of_range("Queue is empty");
        return head->value;
    }

    bool empty() const {
        return head == nullptr;
    }

    class Iterator {
    public:
        using iterator_category = std::forward_iterator_tag;
        using value_type = T;
        using difference_type = std::ptrdiff_t;
        using pointer = T*;
        using reference = T&;

        Iterator(Node* node) : current(node) {}

        reference operator*() const { return current->value; }
        pointer operator->() const { return &current->value; }

        Iterator& operator++() {
            if (current) current = current->next;
            return *this;
        }

        Iterator operator++(int) {
            Iterator temp = *this;
            ++(*this);
            return temp;
        }

        friend bool operator==(const Iterator& a, const Iterator& b) {
            return a.current == b.current;
        }

        friend bool operator!=(const Iterator& a, const Iterator& b) {
            return a.current != b.current;
        }

    private:
        Node* current;
    };

    Iterator begin() { return Iterator(head); }
    Iterator end() { return Iterator(nullptr); }
};