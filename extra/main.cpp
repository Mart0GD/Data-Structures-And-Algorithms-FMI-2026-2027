#include <iostream>
#include "calculator.hpp"


int main(void)
{
    calculator calc("1+-2 * 3 - (2 * 2 * 2) % 2");
    calculator calc2;

    calc2 = calc;
    calc2.type('+');
    calc2.type('1');
    
    calc2.print();
    int res = calc2.eval();

    std::cout << "Result is: " << res << std::endl;
    return 0;
}
