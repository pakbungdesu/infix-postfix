#ifndef MYLIB_H
#define MYLIB_H

#include <string>
#include <stdexcept>

namespace MyLib {

    template <typename T>
    class MyStack {
    private:
        int len;
        int top;
        T* arr;

        void deleteStack() {
            if (arr != nullptr) {
                delete[] arr;
                arr = nullptr;
            }
        }

    public:
        MyStack() : len(0), top(-1), arr(nullptr) {}
        MyStack(int size) : len(size), top(-1) {
            arr = new T[size];
        }
        ~MyStack() { deleteStack(); }

        // Copy Assignment
        MyStack& operator=(const MyStack& other) {
            if (this != &other) {
                deleteStack();
                len = other.len;
                top = other.top;
                arr = new T[len];
                for (int i = 0; i <= top; i++) arr[i] = other.arr[i];
            }
            return *this;
        }

        void push(T value) {
            if (top >= len - 1) {
                throw std::runtime_error("Stack Overflow: Cannot push to a full stack.");
            }
            arr[++top] = value;
        }

        T pop() {
            if (isEmpty()) {
                throw std::runtime_error("Stack Underflow: Cannot pop from an empty stack.");
            }
            return arr[top--];
        }

        T peek() const {
            if (isEmpty()) {
                throw std::runtime_error("Stack is empty: Cannot peek.");
            }
            return arr[top];
        }

        bool isEmpty() const { return top == -1; }
    };

    class Implementation {
    private:
        std::string source;
        int getPriority(char oper, bool inStack);
        bool isOperator(char c);

    public:
        Implementation(std::string src);
        std::string infixToPostfix();
        std::string postfixToInfix();
    };

} // namespace MyLib

#endif