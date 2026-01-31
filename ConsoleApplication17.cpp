#include <exception>
#include <string>
#include <iostream>

class AppException : public std::exception {
protected:
    std::string message;
public:
    explicit AppException(const std::string& msg) : message(msg) {}
    const char* what() const noexcept override {
        return message.c_str();
    }
};


class ListException : public AppException {
public:
    explicit ListException(const std::string& msg)
        : AppException("List error: " + msg) {
    }
};

class EmptyListException : public ListException {
public:
    EmptyListException()
        : ListException("attempt to delete from empty list") {
    }
};

class MemoryException : public AppException {
public:
    MemoryException()
        : AppException("Memory allocation failed") {
    }
};

class MathException : public AppException {
public:
    explicit MathException(const std::string& msg)
        : AppException("Math error: " + msg) {
    }
};

class DivisionByZeroException : public MathException {
public:
    DivisionByZeroException()
        : MathException("division by zero") {
    }
};

class FileException : public AppException {
public:
    explicit FileException(const std::string& msg)
        : AppException("File error: " + msg) {
    }
};

template<typename T>
class DoublyLinkedList {
private:
    struct Node {
        T data;
        Node* prev;
        Node* next;
        Node(const T& value) : data(value), prev(nullptr), next(nullptr) {}
    };

    Node* head;
    Node* tail;

public:
    DoublyLinkedList() : head(nullptr), tail(nullptr) {}

    ~DoublyLinkedList() {
        while (head) {
            popFront();
        }
    }

    bool isEmpty() const {
        return head == nullptr;
    }

    void pushBack(const T& value) {
        Node* node = nullptr;
        try {
            node = new Node(value);
        }
        catch (const std::bad_alloc&) {
            throw MemoryException();
        }

        if (isEmpty()) {
            head = tail = node;
        }
        else {
            tail->next = node;
            node->prev = tail;
            tail = node;
        }
    }

    void popFront() {
        if (isEmpty()) {
            throw EmptyListException();
        }

        Node* temp = head;
        head = head->next;

        if (head)
            head->prev = nullptr;
        else
            tail = nullptr;

        delete temp;
    }

    T& front() {
        if (isEmpty()) {
            throw EmptyListException();
        }
        return head->data;
    }
};


int main() {
    DoublyLinkedList<int> list;

    try {
        list.popFront();
    }
    catch (const AppException& ex) {
        std::cerr << "Exception caught: " << ex.what() << std::endl;
    }

    try {
        list.pushBack(10);
        list.pushBack(20);
        std::cout << "First element: " << list.front() << std::endl;
    }
    catch (const AppException& ex) {
        std::cerr << ex.what() << std::endl;
    }

    return 0;
}
