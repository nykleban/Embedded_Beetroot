#include <iostream>
#include "etl/vector.h"
using namespace std;


int main()
{
    etl::vector<int, 10> vec;
    vec.push_back(5);
    std::cout << "Value at index 0: " << vec[0] << std::endl;
    
    return 0;
}