
#include <iostream>
#include <string>
using namespace std;

template <typename T>
class MyStack {
private:
	int len;
    int top;
    T* arr;

    void deleteStack() {
        if (this->arr != nullptr) {
            delete[] this->arr;
            this->arr = nullptr;// prevent double-deletion
        }
    }

public:
    MyStack() : len(0), top(-1), arr(nullptr) {}

    MyStack(int size) {
        this->len = size;
        this->arr = new T[size];
        this->top = -1;
    }

	~MyStack() {
		deleteStack();
	}

    MyStack& operator=(const MyStack& other) {
        if (this != &other) {
            deleteStack();
            this->len = other.len;
            this->top = other.top;
            this->arr = new T[this->len];
            for (int i = 0; i <= top; i++) {
                this->arr[i] = other.arr[i];
            }
        }
        return *this;
    }

	void push(T value) {
		if (this->top < this->len - 1) {
			this->top++;
			this->arr[this->top] = value;
		}
		else {
			cout << "Stack is full." << endl;
		}
	}

    T pop() {
		if (top >= 0) {
			T value = this->arr[this->top];
			this->arr[this->top] = '\0'; // Clear the popped value
			this->top--;
			return value;
		}
		else {
			cout << "Stack is empty." << endl;
			return T(); // Return null character to indicate stack is empty
		}
    }

    T peek() {
        return (top >= 0) ? arr[top] : '\0';
    }

	bool isEmpty() { 
		return top == -1; 
	}

	void showStack() {
		for (int i = this->top; i >= 0; i--) {
			cout << this->arr[i] << endl;
		}
	}
};


class Implementation {
private:
    string source;

    int getPriority(char oper, bool inStack) {
        switch (oper) {
        case '*': case '/': case '%': return 3;
        case '+': case '-': return 2;
        case '(': return inStack ? 0 : 4; // '(' has high incoming, low in-stack priority
        default: return 0;
        }
    }

    bool isOperator(char c) {
        return (c == '+' || c == '-' || c == '*' || c == '/' || c == '%');
    }

public:
    Implementation(string src) : source(src) {}

    string infixToPostfix() {
        MyStack<char> charStack(source.length()); // Stack of chars
        string postfix = "";
        for (char c : source) {
            if (isalnum(c)) postfix += c;
            else if (c == '(') charStack.push(c);
            else if (c == ')') {
                while (!charStack.isEmpty() && charStack.peek() != '(') {
                    postfix += charStack.pop();
                    charStack.pop();
                } 
            }
            else {
                while (!charStack.isEmpty() && getPriority(charStack.peek(), true) >= getPriority(c, false))
                    postfix += charStack.pop();
                charStack.push(c);
            }
        }
        while (!charStack.isEmpty()) postfix += charStack.pop();
        return postfix;
    }

    string postfixToInfix() {
        MyStack<string> stringStack(source.length()); // Stack of strings
        for (char c : source) {
            if (isalnum(c)) {
                stringStack.push(string(1, c));
            }
            else {
                string op2 = stringStack.pop();
                string op1 = stringStack.pop();
                stringStack.push("(" + op1 + c + op2 + ")");
            }
        }
        return stringStack.pop();
    }
};



int main() {
    Implementation p2i("ab+c*");
    cout << "Postfix to Infix: " << p2i.postfixToInfix() << endl; // ((a+b)*c)

    Implementation i2p("a+b*c");
    cout << "Infix to Postfix: " << i2p.infixToPostfix() << endl; // abc*+

    return 0;
}
