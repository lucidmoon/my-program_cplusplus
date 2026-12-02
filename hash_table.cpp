#include <iostream>
#include <vector>
#include <list>
#include <string>
#include <utility> // For std::pair

class HashTable {
private:
    int capacity; // Number of buckets
    // Each bucket is a linked list storing {key, value} pairs
    std::vector<std::list<std::pair<std::string, int>>> table;

    // 1. Custom Hash Function (Polynomial Rolling Hash)
    int hashFunction(const std::string& key) const {
        unsigned long hash = 0;
        for (char ch : key) {
            hash = (hash * 31) + ch;
        }
        return hash % capacity; // Compress into valid bucket index
    }

public:
    // Constructor initializes the table with empty buckets
    HashTable(int size = 10) : capacity(size) {
        table.resize(capacity);
    }

    // 2. Insert or Update a Key-Value Pair
    void insert(const std::string& key, int value) {
        int index = hashFunction(key);
        
        // Check if key already exists in this bucket; if so, update it
        for (auto& pair : table[index]) {
            if (pair.first == key) {
                pair.second = value;
                return;
            }
        }
        
        // Otherwise, append the new pair to the bucket's list
        table[index].push_back({key, value});
    }

    // 3. Search for a Key
    bool get(const std::string& key, int& result) const {
        int index = hashFunction(key);
        
        for (const auto& pair : table[index]) {
            if (pair.first == key) {
                result = pair.second;
                return true; // Found
            }
        }
        return false; // Not found
    }

    // 4. Delete a Key
    bool remove(const std::string& key) {
        int index = hashFunction(key);
        auto& bucket = table[index];
        
        for (auto it = bucket.begin(); it != bucket.end(); ++it) {
            if (it->first == key) {
                bucket.erase(it);
                return true;
            }
        }
        return false;
    }

    // Helper to visualize the internal buckets
    void display() const {
        for (int i = 0; i < capacity; ++i) {
            std::cout << "Bucket " << i << ": ";
            for (const auto& pair : table[i]) {
                std::cout << "[" << pair.first << ": " << pair.second << "] -> ";
            }
            std::cout << "NULL\n";
        }
    }
};

int main() {
    HashTable prices(5); // Small capacity (5) to easily see collisions

    prices.insert("apple", 100);
    prices.insert("banana", 60);
    prices.insert("orange", 80);
    prices.insert("grape", 120);
    prices.insert("mango", 150);

    prices.display();

    int val;
    if (prices.get("orange", val)) {
        std::cout << "\nFound orange: " << val << "\n";
    }

    prices.remove("banana");
    std::cout << "After removing banana:\n";
    prices.display();

    return 0;
}
