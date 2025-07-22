// clang++ -std=c++17 -I/opt/homebrew/include -L/opt/homebrew/lib test.cpp -o test
#include <boost/functional/hash.hpp>
#include <iostream>
#include <string>

int main() {
    std::string s = "Hello";
    std::size_t hash = boost::hash<std::string>()(s);
    std::cout << "Hash: " << hash << std::endl;
    return 0;
}

