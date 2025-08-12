#include <iostream>
#include "sum.h"
#include <Eigen/Dense>

int main()
{
    std::cout << "Hello!" << std::endl;
    std::cout << "Sum = " << sum(10.0f, 20) << std::endl;

    Eigen::Vector2d v2{1.0, 2.0};
    std::cout << v2.norm() << std::endl;
}