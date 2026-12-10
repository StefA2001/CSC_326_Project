#include <iostream>
#include <string>
#include <stack>
#include <queue>
#include <vector>
#include <stdexcept>

using namespace std;


// containers
// Linked list node
struct Node {
    int data;
    Node* next;
};

// Using vector backed stack because push, pop, and top are all O(1). top is the back
class Stack {
private:
    vector<int> values;

public:
    // Checks if stack is empty
    bool empty() const {
        return values.empty();
    }

    // returns size as int
    int size() const {
        return static_cast<int>(values.size());
    }

    // adds value on top of stack
    void push(int value) {
        cout << "\tPush Time Complexity: O(1), Auxiliary Space: O(1)" << endl;
        values.push_back(value);
    }

    // returs top value
    int top() const {
        cout << "\tTop Time Complexity: O(1), Auxiliary Space: O(1)" << endl;
        if (empty()) throw underflow_error("empty stack");
        return values.back();
    }

    // removes top value
    void pop() {
        cout << "\tPop Time Complexity: O(1), Auxiliary Space: O(1)" << endl;
        if (empty()) throw underflow_error("empty stack");
        values.pop_back();
    }

    // print stack left to right
    void print() const {
        cout << "\t" << "Stack:  index[value]: top -> ";
        for (int i = size() - 1; i >= 0; --i) {
            cout << i << "[" << values[i] << "]";
            if (i > 0) cout << " - ";
        }
        if (empty()) cout << "(empty, pop would underflow)";
        cout << " <- bottom" << endl;
        cout << "\t" << "size = " << size() << ", Display Time Complexity: O(n), Auxiliary Space: O(1)" << endl;
    }
};