#include "Map.h"
#include <iostream>
#include <fstream>
#include <string>
#include <utility>

using namespace mymap;

// Prints one line to console and file
void printLine(std::ostream& screen, std::ostream& log, const std::string& text) {
    screen << text << std::endl;
    log << text << std::endl;
}

// Prints test result to console and file
void showResult(std::ostream& screen, std::ostream& log, const std::string& name, bool ok) {
    if (ok) {
        printLine(screen, log, name + " [OK]");
    } else {
        printLine(screen, log, name + " [FAIL]");
    }
}

int main() {
    std::ofstream log("log.txt");
    if (!log) {
        std::cerr << "Could not create log.txt" << std::endl;
        return 1;
    }

    printLine(std::cout, log, "MAP TESTS");

    Map map1, map2;

    // Test 1: create
    printLine(std::cout, log, "\nTest 1: create");

    map1 += std::make_pair(std::string("math"), 10);
    printLine(std::cout, log, "Inserted math -> 10");

    map1 += std::make_pair(std::string("physics"), 8);
    printLine(std::cout, log, "Inserted physics -> 8");

    map1 += std::make_pair(std::string("history"), 7);
    printLine(std::cout, log, "Inserted history -> 7 with operator+=");

    printLine(std::cout, log, "map1: " + map1.toString());

    showResult(std::cout, log, "1.1 create finished", true);

    // Test 2: read
    printLine(std::cout, log, "\nTest 2: read");
    printLine(std::cout, log, "Reading values from map1");

    showResult(std::cout, log, "2.1 read math", map1["math"] == 10);
    showResult(std::cout, log, "2.2 read physics", map1["physics"] == 8);
    showResult(std::cout, log, "2.3 read history", map1["history"] == 7);

    // Test 3: update
    printLine(std::cout, log, "\nTest 3: update");

    map1 *= std::make_pair(std::string("math"), 100);
    printLine(std::cout, log, "Updated math to 100");

    map1 *= std::make_pair(std::string("physics"), 9);
    printLine(std::cout, log, "Updated physics to 9 with operator*=");

    printLine(std::cout, log, "map1: " + map1.toString());

    showResult(std::cout, log, "3.1 updated math", map1["math"] == 100);
    showResult(std::cout, log, "3.2 updated physics", map1["physics"] == 9);

    // Test 4: deep copy
    printLine(std::cout, log, "\nTest 4: deep copy");

    map2 = map1;
    printLine(std::cout, log, "Copied map1 into map2");
    printLine(std::cout, log, "map2: " + map2.toString());

    map1 *= std::make_pair(std::string("math"), 500);
    printLine(std::cout, log, "Changed map1 math to 500");
    printLine(std::cout, log, "map1: " + map1.toString());
    printLine(std::cout, log, "map2: " + map2.toString());

    showResult(std::cout, log, "4.1 copied object unchanged", map2["math"] == 100);
    showResult(std::cout, log, "4.2 objects are different", map1 != map2);

    // Test 5: delete
    printLine(std::cout, log, "\nTest 5: delete");

    map1 -= "history";
    printLine(std::cout, log, "Removed history");
    printLine(std::cout, log, "map1: " + map1.toString());

    try {
        map1["history"];
        showResult(std::cout, log, "5.1 delete history", false);
    }
    catch (const std::out_of_range&) {
        showResult(std::cout, log, "5.1 delete history", true);
    }

    map1 -= "physics";
    printLine(std::cout, log, "Removed physics with operator-=");
    printLine(std::cout, log, "map1: " + map1.toString());

    try {
        map1["physics"];
        showResult(std::cout, log, "5.2 delete physics", false);
    }
    catch (const std::out_of_range&) {
        showResult(std::cout, log, "5.2 delete physics", true);
    }

    // Test 6: exceptions
    printLine(std::cout, log, "\nTest 6: exceptions");

    try {
        map1 += std::make_pair(std::string("math"), 1);
        showResult(std::cout, log, "6.1 duplicate key", false);
    }
    catch (const Map::MapException& e) {
        printLine(std::cout, log, std::string("Caught MapException: ") + e.what());
        showResult(std::cout, log, "6.1 duplicate key", true);
    }

    try {
        map1["geography"];
        showResult(std::cout, log, "6.2 missing key", false);
    }
    catch (const std::out_of_range& e) {
        printLine(std::cout, log, std::string("Caught out_of_range: ") + e.what());
        showResult(std::cout, log, "6.2 missing key", true);
    }

    try {
        map1 += std::make_pair(std::string(""), 4);
        showResult(std::cout, log, "6.3 empty key", false);
    }
    catch (const std::invalid_argument& e) {
        printLine(std::cout, log, std::string("Caught invalid_argument: ") + e.what());
        showResult(std::cout, log, "6.3 empty key", true);
    }

    // Test 7: comparison
    printLine(std::cout, log, "\nTest 7: comparison");

    Map a, b, c;

    a += std::make_pair(std::string("x"), 1);
    a += std::make_pair(std::string("y"), 2);

    b += std::make_pair(std::string("x"), 1);
    b += std::make_pair(std::string("y"), 2);

    c += std::make_pair(std::string("x"), 1);

    printLine(std::cout, log, "a: " + a.toString());
    printLine(std::cout, log, "b: " + b.toString());
    printLine(std::cout, log, "c: " + c.toString());

    showResult(std::cout, log, "7.1 a == b", a == b);
    showResult(std::cout, log, "7.2 a != b", !(a != b));
    showResult(std::cout, log, "7.3 c < a", c < a);
    showResult(std::cout, log, "7.4 a > c", a > c);

    // Test 8: clean
    printLine(std::cout, log, "\nTest 8: clean");

    printLine(std::cout, log, "Before clean: " + b.toString());
    !b;
    printLine(std::cout, log, "After clean: " + b.toString());

    showResult(std::cout, log, "8.1 clean works", b.toString().find("size=0") != std::string::npos);

    printLine(std::cout, log, "");
    printLine(std::cout, log, "TESTS FINISHED");

    log.close();
    return 0;
}