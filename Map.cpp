#include "Map.h"
#include <sstream>
#include <string>

namespace mymap
{
    class Map::Impl 
    {
    public:
        struct Item {
            std::string key;
            int value;
        };

        Item* data;
        int size;
        int capacity;

        Impl() {
            data = NULL;
            size = 0;
            capacity = 0;
        }

        ~Impl() {
            delete[] data;
        }

        // Searches for key and returns its index
        int findIndex(const std::string& key) const {
            for (int i = 0; i < size; ++i) {
                if (data[i].key == key) {
                    return i;
                }
            }

            return -1;
        }

        // Makes array bigger when it is full
        void expand() {
            int tempCapacity;

            if (capacity == 0) {
                tempCapacity = 4;
            } else {
                tempCapacity = capacity * 2;
            }

            Item* biggerArray = new Item[tempCapacity];

            // Makes copy of old elements
            for (int i = 0; i < size; ++i) {
                biggerArray[i].key = data[i].key;
                biggerArray[i].value = data[i].value;
            }

            delete[] data;
            data = biggerArray;
            capacity = tempCapacity;
        }
    };

    Map::Map() {
        pImpl = new Impl();
    }

    Map::~Map() {
        delete pImpl;
    }


    // deep copy constructor
    Map::Map(const Map& other) {
        pImpl = new Impl();

        pImpl->size = other.pImpl->size;
        pImpl->capacity = other.pImpl->capacity;

        if (pImpl->capacity > 0) {
            pImpl->data = new Impl::Item[pImpl->capacity];

            // Copy all elements from other object
            for (int i = 0; i < pImpl->size; ++i) {
                pImpl->data[i] = other.pImpl->data[i];
            }
        } else {
            pImpl->data = NULL;
        }
    }

    // deep copy assignment
    Map& Map::operator=(const Map& other) {
        if (this != &other) {
            delete[] pImpl->data;

            pImpl->size = other.pImpl->size;
            pImpl->capacity = other.pImpl->capacity;

            if (pImpl->capacity > 0) {
                pImpl->data = new Impl::Item[pImpl->capacity];

                // Copy all elements from other object
                for (int i = 0; i < pImpl->size; ++i) {
                    pImpl->data[i] = other.pImpl->data[i];
                }

            } else {
                pImpl->data = NULL;
            }
        }

        return *this;
    }

    // toString
    std::string Map::toString() const {
        std::stringstream ss;
        ss << "Map(size=" << pImpl->size << "): ";

        for (int i = 0; i < pImpl->size; ++i) {
            ss << pImpl->data[i].key << "->" << pImpl->data[i].value << " ";
        }

        return ss.str();
    }


    // create
    void Map::operator+=(const std::pair<std::string, int>& p) {
        if (p.first.empty()) {
            throw std::invalid_argument("Key cannot be empty");
        }

        if (pImpl->findIndex(p.first) != -1) {
            throw MapException("Duplicate key");
        }

        // If array is full, increase capacity
        if (pImpl->size == pImpl->capacity) {
            pImpl->expand();
        }

        pImpl->data[pImpl->size].key = p.first;
        pImpl->data[pImpl->size].value = p.second;
        pImpl->size++;
    }

    // delete
    void Map::operator-=(const std::string& key) {
        int index = pImpl->findIndex(key);

        if (index == -1) {
            throw std::out_of_range("Key not found");
        }

        // Shift elements left after deletion
        for (int i = index; i < pImpl->size - 1; ++i) {
            pImpl->data[i] = pImpl->data[i + 1];
        }

        pImpl->size--;
    }

    // update
    void Map::operator*=(const std::pair<std::string, int>& p) {
        int index = pImpl->findIndex(p.first);

        if (index == -1) {
            throw std::out_of_range("Key not found");
        }

        pImpl->data[index].value = p.second;
    }

    // read
    int Map::operator[](const std::string& key) const {
        int index = pImpl->findIndex(key);

        if (index == -1) {
            throw std::out_of_range("Key not found");
        }

        return pImpl->data[index].value;
    }

    // clean
    bool Map::operator!() {
        // Removes all stored elements
        delete[] pImpl->data;

        pImpl->capacity = 0;
        pImpl->size = 0;
        pImpl->data = NULL;

        return true;
    }


    // Comparison operators
    bool Map::operator==(const Map& other) const {
        if (pImpl->size != other.pImpl->size)
            return false;

        for (int i = 0; i < pImpl->size; ++i) {
            if (pImpl->data[i].key != other.pImpl->data[i].key || 
                pImpl->data[i].value != other.pImpl->data[i].value)
                return false;
        }

        return true;
    }

    bool Map::operator!=(const Map& other) const {
        return !(*this == other);
    }

    bool Map::operator<(const Map& other) const {
        if (pImpl->size != other.pImpl->size)
            return pImpl->size < other.pImpl->size;

        for (int i = 0; i < pImpl->size; ++i) {
            if (pImpl->data[i].key != other.pImpl->data[i].key)
                return pImpl->data[i].key < other.pImpl->data[i].key;

            if (pImpl->data[i].value != other.pImpl->data[i].value)
                return pImpl->data[i].value < other.pImpl->data[i].value;
        }

        return false;
    }

    bool Map::operator<=(const Map& other) const {
        return (*this < other) || (*this == other);
    }

    bool Map::operator>(const Map& other) const {
        return !(*this <= other);
    }

    bool Map::operator>=(const Map& other) const {
        return !(*this < other);
    }
}