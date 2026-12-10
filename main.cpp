#include "heading.h"

//Main specifically calls these functions so their prototypes must be here
int readChoice(const string& prompt, int low, int high);
void arrayMenu(int data[], int& size, int capacity);
void listMenu(Node*& head);
void clear(Node*& head);
void stackMenu(Stack& s);
void queueMenu(queue<int>& q);

// main menu creates structures and frees nodes and arrays on exit
int main() {
    int* data = nullptr;
    int size = 0;
    int capacity = 0;
    Node* head = nullptr;
    Stack s;
    queue<int> q;

    int choice = -1; //we use 0-4 so we start with -1
    while (choice != 0) {
        cout << endl << "DATA STRUCTURE VISUALIZER" << endl << endl;
        cout << "1. Array" << endl
            << "2. Singly linked list" << endl
            << "3. Stack" << endl
            << "4. Queue" << endl
            << "0. Exit" << endl << endl;

        choice = readChoice("Choice: ", 0, 4);
        cout << endl;

        if (choice == 1) {
            if (data == nullptr) {
                capacity = readChoice("Enter array capacity (1 to 20): ", 1, 20);
                data = new int[capacity];
            }
            arrayMenu(data, size, capacity);
            delete[] data; //free array when leaving
            data = nullptr;
            size = 0;
        }
        else if (choice == 2) {
            listMenu(head);
            clear(head); //free nodes when leaving
        }
        else if (choice == 3) {
            stackMenu(s);
            s = Stack(); //empty stack when leaving
        }
        else if (choice == 4) {
            queueMenu(q);
            q = queue<int>(); //empty queue when leaving
        }
    }

    cout << "Goodbye!" << endl;
    return 0;
}