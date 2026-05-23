#include "ArithmeticExpression.h"
int main() {



    ArithmeticExpression machine("142 - 18 * 32 + 17");
    std::cout << machine.getResult() << std::endl;
    std::cout << machine.getExpression() << std::endl;
    machine.print_Expression_from_Tree();

    std::cout << machine.getPostfixString() << std::endl;

    return 0;
}

