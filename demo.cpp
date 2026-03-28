#include "Map.h"
#include <iostream>
#include <utility>

using namespace mymap;

int main() {
    Map m;
    
    // CRUD

    // create
    m += std::make_pair(std::string("math"), 10);
    m += std::make_pair(std::string("physics"), 8);
    std::cout << "After create: " << m.toString() << std::endl;


    // read
    std::cout << "Value of math = " << m["math"] << std::endl;

    // update
    m *= std::make_pair(std::string("math"), 100);
    std::cout << "After update: " << m.toString() << std::endl;

    // delete
    m -= "physics";
    std::cout << "After delete: " << m.toString() << std::endl;

    // deep copy
    Map copy = m;
    std::cout << "Copy: " << copy.toString() << std::endl;


    copy *= std::make_pair(std::string("math"), 200);
    // comparison
    std::cout << "m == copy: " << (m == copy) << std::endl;
    std::cout << "m != copy: " << (m != copy) << std::endl;
    std::cout << "m < copy: " << (m < copy) << std::endl;
    std::cout << "m <= copy: " << (m <= copy) << std::endl;
    std::cout << "m > copy: " << (m > copy) << std::endl;
    std::cout << "m >= copy: " << (m >= copy) << std::endl;

    // clean
    !copy;
    std::cout << "After clean: " << copy.toString() << std::endl;

    return 0;
}