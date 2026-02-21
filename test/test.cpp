/*
#include <catch2/catch_test_macros.hpp>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include "AVLTree.h" 

using namespace std;

// Test 1: Basic Insertions and Duplicates
TEST_CASE("Test 1: Basic Insertions and Duplicates", "[Project1]") {
    AVLTree tree;
    stringstream buffer;
    streambuf* oldCout = cout.rdbuf(buffer.rdbuf()); 

    //successful insert
    tree.insert("Adam", "12345678");
    REQUIRE(buffer.str() == "successful\n");
    buffer.str(""); 

    //duplicate ID
    tree.insert("Eve", "12345678");
    REQUIRE(buffer.str() == "unsuccessful\n");
    buffer.str("");

    //another successful insert
    tree.insert("Josh", "87654321");
    REQUIRE(buffer.str() == "successful\n");
    buffer.str("");

    cout.rdbuf(oldCout); 
}

// Test 2: Edge Cases
TEST_CASE("Test 2: Edge Cases", "[Project1]") {
    AVLTree tree;
    stringstream buffer;
    streambuf* oldCout = cout.rdbuf(buffer.rdbuf());

    //remove from empty tree
    tree.remove("12345678");
    REQUIRE(buffer.str() == "unsuccessful\n");
    buffer.str("");

    //search in empty tree
    tree.search("12345678");
    REQUIRE(buffer.str() == "unsuccessful\n");
    buffer.str("");

    tree.insert("Adam", "12345678");
    buffer.str("");

    //search for non-existent ID/Name
    tree.search("87654321");
    REQUIRE(buffer.str() == "unsuccessful\n");
    buffer.str("");

    tree.search("Eve");
    REQUIRE(buffer.str() == "unsuccessful\n");
    buffer.str("");

    //removeInorder out of bounds
    tree.removeInorder(5);
    REQUIRE(buffer.str() == "unsuccessful\n");

    cout.rdbuf(oldCout);
}

// Test 3: All 4 Rotations
TEST_CASE("Test 3: All 4 Rotations", "[Project1]") {
    stringstream buffer;
    streambuf* oldCout = cout.rdbuf(buffer.rdbuf());

    //Left-Left Case
    AVLTree treeLL;
    treeLL.insert("C", "30000000"); treeLL.insert("B", "20000000"); treeLL.insert("A", "10000000");
    buffer.str(""); treeLL.printPreorder();
    REQUIRE(buffer.str() == "B, A, C\n");

    //Right-Right Case
    AVLTree treeRR;
    buffer.str("");
    treeRR.insert("A", "10000000"); treeRR.insert("B", "20000000"); treeRR.insert("C", "30000000");
    buffer.str(""); treeRR.printPreorder();
    REQUIRE(buffer.str() == "B, A, C\n");

    //Left-Right Case
    AVLTree treeLR;
    buffer.str("");
    treeLR.insert("C", "30000000"); treeLR.insert("A", "10000000"); treeLR.insert("B", "20000000");
    buffer.str(""); treeLR.printPreorder();
    REQUIRE(buffer.str() == "B, A, C\n");

    //Right-Left Case
    AVLTree treeRL;
    buffer.str("");
    treeRL.insert("A", "10000000"); treeRL.insert("C", "30000000"); treeRL.insert("B", "20000000");
    buffer.str(""); treeRL.printPreorder();
    REQUIRE(buffer.str() == "B, A, C\n");

    cout.rdbuf(oldCout);
}

// Test 4: Deletion Cases
TEST_CASE("Test 4: Deletion Cases", "[Project1]") {
    AVLTree tree;
    stringstream buffer;
    streambuf* oldCout = cout.rdbuf(buffer.rdbuf());

    tree.insert("N20", "20000000");
    tree.insert("N10", "10000000");
    tree.insert("N30", "30000000");
    tree.insert("N15", "15000000");
    tree.insert("N25", "25000000");
    tree.insert("N40", "40000000");
    buffer.str("");

    //delete node with 0 children
    tree.remove("15000000");
    REQUIRE(buffer.str() == "successful\n");
    buffer.str(""); tree.printInorder();
    REQUIRE(buffer.str() == "N10, N20, N25, N30, N40\n");

    //delete node with 1 child
    buffer.str(""); tree.remove("10000000");
    REQUIRE(buffer.str() == "successful\n");

    //delete node with 2 children
    buffer.str(""); tree.remove("30000000");
    REQUIRE(buffer.str() == "successful\n");
    buffer.str(""); tree.printInorder();
    REQUIRE(buffer.str() == "N20, N25, N40\n"); 

    cout.rdbuf(oldCout);
}

// Test 5: Large Data Test
TEST_CASE("Test 5: Large Data Test", "[Project1]") {
    AVLTree tree;

    // Insert 100 nodes
    for (int i = 0; i < 100; i++) {
        string id = to_string(10000000 + i); 
        tree.insert("Student", id);
    }

    // Remove 10 nodes
    for (int i = 0; i < 10; i++) {
        string id = to_string(10000000 + i);
        tree.remove(id);
    }

    stringstream buffer;
    streambuf* oldCout = cout.rdbuf(buffer.rdbuf());

    // Test search existing
    tree.search("10000010");
    REQUIRE(buffer.str() == "Student\n");
    buffer.str("");

    // Test search removed
    tree.search("10000000");
    REQUIRE(buffer.str() == "unsuccessful\n");
    buffer.str(""); 

    // Test height is balanced
    tree.printLevelCount();
    int height = stoi(buffer.str());
    REQUIRE((height > 5 && height < 10)); 

    cout.rdbuf(oldCout);
}

*/