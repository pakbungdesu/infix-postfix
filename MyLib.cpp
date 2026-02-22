#include "MyLib.h"
#include <cctype>

namespace MyLib {

    Implementation::Implementation(std::string src) : source(src) {}

    int Implementation::getPriority(char oper, bool inStack) {
        switch (oper) {
        case '*': case '/': case '%': return 3;
        case '+': case '-': return 2;
        case '(': return inStack ? 0 : 4;
        default: return 0;
        }
    }

    bool Implementation::isOperator(char c) {
        return (c == '+' || c == '-' || c == '*' || c == '/' || c == '%');
    }

    std::string Implementation::infixToPostfix() {
        MyStack<char> charStack(source.length());
        std::string postfix = "";
        for (char c : source) {
            if (std::isalnum(c)) postfix += c;
            else if (c == '(') charStack.push(c);
            else if (c == ')') {
                while (!charStack.isEmpty() && charStack.peek() != '(')
                    postfix += charStack.pop();
                charStack.pop();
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

    std::string Implementation::postfixToInfix() {
        MyStack<std::string> stringStack(source.length());
        for (char c : source) {
            if (std::isalnum(c)) {
                stringStack.push(std::string(1, c));
            }
            else if (isOperator(c)) {
                std::string op2 = stringStack.pop();
                std::string op1 = stringStack.pop();
                stringStack.push("(" + op1 + c + op2 + ")");
            }
        }
        return stringStack.pop();
    }
}