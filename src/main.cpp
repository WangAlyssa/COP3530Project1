#include <iostream>
#include <string>
#include <regex>
#include "AVLTree.h"
using namespace std;

// Helper functions for input validation
bool isValidName(const string& name) {
    if (name.empty()) return false;
    for (char c : name) {
        if (!isalpha(c) && c != ' ') {
            return false;
        }
    }
    return true;
}

// GatorID must be exactly 8 digits
bool isValidID(const string& id) {
    if (id.length() != 8) return false;
    for (char c : id) {
        if (!isdigit(c)) return false;
    }
    return true;
}

// Main function to process commands
int main() {
    AVLTree tree;
    string numLinesStr;
    
    if (!getline(cin, numLinesStr)) return 0;
    
    int numLines = 0;
    try {
        numLines = stoi(numLinesStr);
    } catch (...) {
        return 0;
    }

    // Define regex patterns for command validation
    regex insertReg("^insert\\s+\"([^\"]*)\"\\s+(\\S+)\\s*$");
    regex removeReg("^remove\\s+(\\S+)\\s*$");
    regex searchNameReg("^search\\s+\"([^\"]*)\"\\s*$");
    regex searchIdReg("^search\\s+(\\S+)\\s*$");
    regex removeInorderReg("^removeInorder\\s+(\\S+)\\s*$");

    // Process each command
    for (int i = 0; i < numLines; i++) {
        string line;
        getline(cin, line);
        
        smatch match;

        // Check which command it is and validate inputs
        if (regex_match(line, match, insertReg)) {
            string name = match[1];
            string id = match[2];
            if (isValidName(name) && isValidID(id)) {
                tree.insert(name, id);
            } else {
                cout << "unsuccessful\n";
            }
        } 
        else if (regex_match(line, match, removeReg)) {
            string id = match[1];
            if (isValidID(id)) {
                tree.remove(id);
            } else {
                cout << "unsuccessful\n";
            }
        } 
        else if (regex_match(line, match, searchNameReg)) {
            string name = match[1];
            if (isValidName(name)) {
                tree.searchName(name);
            } else {
                cout << "unsuccessful\n";
            }
        } 
        else if (regex_match(line, match, searchIdReg)) {
            string id = match[1];
            if (isValidID(id)) {
                tree.searchID(id);
            } else {
                cout << "unsuccessful\n";
            }
        } 
        else if (regex_match(line, match, removeInorderReg)) {
            string n_str = match[1];
            bool validN = true;
            for (char c : n_str) { 
                if (!isdigit(c)) validN = false; 
            }
            if (validN) {
                tree.removeInorder(stoi(n_str));
            } else {
                cout << "unsuccessful\n";
            }
        } 
        else if (line == "printInorder") {
            tree.printInorder();
        } 
        else if (line == "printPreorder") {
            tree.printPreorder();
        } 
        else if (line == "printPostorder") {
            tree.printPostorder();
        } 
        else if (line == "printLevelCount") {
            tree.printLevelCount();
        } 
        else {
            cout << "unsuccessful\n";
        }
    }

    return 0;
}