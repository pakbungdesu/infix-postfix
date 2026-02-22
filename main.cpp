#include <iostream>
#include "MyLib.h"

int main() {
    try {
        MyLib::Implementation converter("a+b*c");
        std::cout << "Postfix: " << converter.infixToPostfix() << std::endl;

        MyLib::Implementation pConverter("ab+c*");
        std::cout << "Infix: " << pConverter.postfixToInfix() << std::endl;
    }
    catch (const std::runtime_error& e) {
        std::cerr << "Library Error: " << e.what() << std::endl;
    }
    return 0;
}