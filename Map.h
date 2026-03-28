#ifndef MAP_H
#define MAP_H

#include <string>
#include <stdexcept>
#include <utility>

// Map implementation created with AI assistance (Claude by Anthropic, anthropic.com)
namespace mymap
{
    class Map
    {
    private:
        class Impl;
        Impl* pImpl;

    public:
        // constructor
        Map();

        // destructor
        ~Map();

        // deep copy
        Map(const Map& other);
        Map& operator=(const Map& other);

        // Prints aggregate information
        std::string toString() const;


        // CRUD/DAVE

        // create (adds a new key-value pair)
        void operator+=(const std::pair<std::string, int>& p);
        // read (returns value by key)
        int operator[](const std::string& key) const;
        // update (changes value of existing key)       
        void operator*=(const std::pair<std::string, int>& p);
        // delete (removes key-value pair)
        void operator-=(const std::string& key);

        // clean (removes all elements)
        bool operator!();


        // Comparison operators

        // Compares if two Map objects are equal
        bool operator==(const Map& other) const;
        // Compares if two Map objects are not equal
        bool operator!=(const Map& other) const;
        // Compares if one Map object is smaller than another   
        bool operator<(const Map& other) const;
        // Compares if one Map object is smaller or equal to another    
        bool operator<=(const Map& other) const;
        // Compares if one Map object is larger than another
        bool operator>(const Map& other) const;
        // Compares if one Map object is larger or equal to another       
        bool operator>=(const Map& other) const;

        // Exception for map errors
        class MapException : public std::runtime_error {
            public:
            MapException(const std::string& msg) : std::runtime_error("Map error: " + msg) {}
        };
    };
}

#endif