#include <iostream>
#include <string>
#include <unordered_map>
#include <functional>
using namespace std;

int main() {
    // 1. Using std::hash directly
    hash<string> hasher;
    cout << "Hash of 'apple': " << hasher("apple") << "\n";

    // 2. Using a hash table via std::unordered_map
    unordered_map<string, int> prices;
    prices["apple"] = 100;
    prices["banana"] = 60;

    // Average O(1) lookup
    if (prices.find("apple") != prices.end()) {
        cout << "Apple price: " << prices["apple"] << "\n";
    }

    return 0;
}
