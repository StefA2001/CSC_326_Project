#include "heading.h"


// menu helper functions
// reads a number keeps asking if bad input
int readInt(const string& prompt) {
    int value;
    cout << prompt;
    while (!(cin >> value)) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "\tInvalid input, enter a whole number." << endl;
        cout << prompt;
    }
    return value;
}

// reads choice and range for all menues, therefore int low and int high
int readChoice(const string& prompt, int low, int high) {
    int value = readInt(prompt);
    while (value < low || value > high) {
        cout << "\tPlease enter a number from " << low << " to " << high << "." << endl;
        value = readInt(prompt);
    }
    return value;
}

// prints array indexes values size and capacity
void printArray(int data[], int size, int capacity) {
    cout << "\t" << "Array:  index[value]: ";
    for (int i = 0; i < capacity; ++i) {
        if (i > 0) cout << " - ";
        if (i < size) cout << i << "[" << data[i] << "]";
        else cout << i << "[ ]";
    }
    cout << endl << "\t" << "size = " << size << ", capacity = " << capacity;
    if (size == capacity) cout << " (full)";
    cout << ", Display Time Complexity: O(n), Auxiliary Space: O(1)" << endl;
}

// linear search returns index or -1
int searchArray(int data[], int size, int target) {
    cout << "\tSearch Time Complexity: O(n), Auxiliary Space: O(1)" << endl;
    int foundIndex = -1; //start not foubd
    for (int i = 0; i < size; ++i) {
        cout << "\t  index " << i << ": " << data[i] << endl;
        if (data[i] == target) {
            foundIndex = i;
            break;
        }
    }
    return foundIndex;
}

// shifts right then puts value at index
void insertAt(int data[], int& size, int insertIndex, int value) {
    cout << "\tInsert Time Complexity: O(n), Auxiliary Space: O(1)" << endl;
    for (int i = size; i > insertIndex; --i) {
        cout << "\t  shift " << data[i - 1] << " from index " << i - 1 << " to " << i << endl;
        data[i] = data[i - 1];
    }
    data[insertIndex] = value;
    ++size;
}

// shifts left to remove value at index
void deleteAt(int data[], int& size, int deleteIndex) {
    cout << "\tRemove Time Complexity: O(n), Auxiliary Space: O(1)" << endl;
    for (int i = deleteIndex; i < size - 1; ++i) {
        cout << "\t  shift " << data[i + 1] << " from index " << i + 1 << " to " << i << endl;
        data[i] = data[i + 1];
    }
    --size;
}

// array menu loop
void arrayMenu(int data[], int& size, int capacity) {
    int choice = -1;
    while (choice != 0) {
        cout << endl << "--- ARRAY ---" << endl;
        printArray(data, size, capacity);
        cout << endl
            << "\t1. Display" << endl
            << "\t2. Search" << endl
            << "\t3. Insert at index" << endl
            << "\t4. Remove at index" << endl
            << "\t0. Back to main menu" << endl << endl;
        choice = readChoice("Choice: ", 0, 4);
        cout << endl;

        if (choice == 1) {
            printArray(data, size, capacity);
        }
        else if (choice == 2) {
            int target = readInt("Value to search: ");
            int foundIndex = searchArray(data, size, target);
            if (foundIndex == -1) cout << target << " not found." << endl;
            else cout << target << " found at index " << foundIndex << "." << endl;
        }
        else if (choice == 3) {
            if (size < capacity) {
                cout << "Pick an index from 0 to " << size << endl;
                int insertIndex = readChoice("Index: ", 0, size);
                int value = readInt("Value: ");
                cout << endl << "Before:" << endl;
                printArray(data, size, capacity);
                insertAt(data, size, insertIndex, value);
                cout << endl << "After:" << endl;
                printArray(data, size, capacity);
            }
            else {
                cout << "Array is full." << endl;
            }
        }
        else if (choice == 4) {
            if (size > 0) {
                cout << "Pick an index from 0 to " << size - 1 << endl;
                int deleteIndex = readChoice("Index: ", 0, size - 1);
                cout << endl << "Before:" << endl;
                printArray(data, size, capacity);
                deleteAt(data, size, deleteIndex);
                cout << endl << "After:" << endl;
                printArray(data, size, capacity);
            }
            else {
                cout << "Array is empty, nothing to remove." << endl;
            }
        }
    }
}

// shows list from head to nullptr
void printList(Node* head) {
    cout << "\t" << "List:   index[value]: head -> ";
    int i = 0;
    while (head != nullptr) {
        cout << i << "[" << head->data << "] -> ";
        head = head->next;
        ++i;
    }
    cout << "nullptr" << endl;
    cout << "\t" << "size = " << i << ", Display Time Complexity: O(n), Auxiliary Space: O(1)" << endl;
}

// finds first node with target or nullptr
Node* findValue(Node* head, int target) {
    cout << "\tSearch Time Complexity: O(n), Auxiliary Space: O(1)" << endl;
    while (head != nullptr) {
        if (head->data == target) return head;
        head = head->next;
    }
    return nullptr;
}

// adds value to front of list
void pushFront(Node*& head, int value) {
    cout << "\tInsert at front Time Complexity: O(1), Auxiliary Space: O(1)" << endl;
    head = new Node{ value, head };
}

// adds value to end of list
void pushBack(Node*& head, int value) {
    cout << "\tInsert at end Time Complexity: O(n), Auxiliary Space: O(1)" << endl;
    Node* n = new Node{ value, nullptr };
    if (head == nullptr) { head = n; return; }
    Node* cur = head;
    while (cur->next != nullptr) cur = cur->next;
    cur->next = n;
}

// adds new node after given node
void insertAfter(Node* previous, int value) {
    Node* n = new Node{ value, previous->next };
    previous->next = n;
}

// deletes first node
void popFront(Node*& head) {
    if (head == nullptr) return;
    Node* oldHead = head;
    head = head->next;
    delete oldHead;
}

// deletes node after given node
void deleteAfter(Node* previous) {
    if (previous == nullptr || previous->next == nullptr) return;
    Node* removed = previous->next;
    previous->next = removed->next;
    delete removed;
}

// deletes first node with target, returns true if deleted, false if not found
bool deleteValue(Node*& head, int target) {
    cout << "\tDelete value Time Complexity: O(n), Auxiliary Space: O(1)" << endl;
    if (head == nullptr) return false;
    if (head->data == target) {
        popFront(head);
        return true;
    }
    Node* previous = head;
    Node* current = head->next;
    while (current != nullptr && current->data != target) {
        previous = current;
        current = current->next;
    }
    if (current == nullptr) return false;
    deleteAfter(previous);
    return true;
}

// deletes every node in list
void clear(Node*& head) {
    cout << "\tClear Time Complexity: O(n), Auxiliary Space: O(1)" << endl;
    while (head != nullptr) {
        Node* removed = head;
        head = head->next;
        delete removed;
    }
}

// linked list menu loop
void listMenu(Node*& head) {
    int choice = -1;
    while (choice != 0) {
        cout << endl << "--- SINGLY LINKED LIST ---" << endl;
        printList(head);
        cout << endl
            << "\t1. Display" << endl
            << "\t2. Search" << endl
            << "\t3. Insert at front" << endl
            << "\t4. Insert at end" << endl
            << "\t5. Insert after a value" << endl
            << "\t6. Delete front" << endl
            << "\t7. Delete a value" << endl
            << "\t8. Clear" << endl
            << "\t0. Back to main menu" << endl << endl;
        choice = readChoice("Choice: ", 0, 8);
        cout << endl;

        if (choice == 1) {
            printList(head);
        }
        else if (choice == 2) {
            int target = readInt("Value to search: ");
            if (findValue(head, target) != nullptr) cout << target << " found." << endl;
            else cout << target << " not found, reached nullptr." << endl;
        }
        else if (choice == 3) {
            int value = readInt("Value: ");
            cout << endl << "Before:" << endl;
            printList(head);
            pushFront(head, value);
            cout << endl << "After:" << endl;
            printList(head);
        }
        else if (choice == 4) {
            int value = readInt("Value: ");
            cout << endl << "Before:" << endl;
            printList(head);
            pushBack(head, value);
            cout << endl << "After:" << endl;
            printList(head);
        }
        else if (choice == 5) {
            int target = readInt("Insert after which value: ");
            int value = readInt("New value: ");
            Node* previous = findValue(head, target);
            if (previous == nullptr) {
                cout << target << " not found, nothing inserted." << endl;
            }
            else {
                cout << endl << "Before:" << endl;
                printList(head);
                insertAfter(previous, value);
                cout << endl << "After:" << endl;
                printList(head);
            }
        }
        else if (choice == 6) {
            if (head == nullptr) {
                cout << "List is empty, nothing to delete." << endl;
            }
            else {
                cout << endl << "Before:" << endl;
                printList(head);
                cout << "\tDelete front Time Complexity: O(1), Auxiliary Space: O(1)" << endl;
                popFront(head);
                cout << endl << "After:" << endl;
                printList(head);
            }
        }
        else if (choice == 7) {
            int target = readInt("Value to delete: ");
            cout << endl << "Before:" << endl;
            printList(head);
            if (!deleteValue(head, target)) cout << target << " not found, nothing deleted." << endl;
            cout << endl << "After:" << endl;
            printList(head);
        }
        else if (choice == 8) {
            cout << endl << "Before:" << endl;
            printList(head);
            clear(head);
            cout << endl << "After:" << endl;
            printList(head);
        }
    }
}

// checks if opening and closing match
bool matches(char opening, char closing) {
    return (opening == '(' && closing == ')') ||
        (opening == '[' && closing == ']') ||
        (opening == '{' && closing == '}');
}

// checks if delimiters are balanced using stack
bool balanced(const string& text) {
    cout << "\tBalanced check Time Complexity: O(n), Auxiliary Space: O(n)" << endl;
    stack<char> openings;

    for (char c : text) {
        if (c == '(' || c == '[' || c == '{') {
            openings.push(c);
        }
        else if (c == ')' || c == ']' || c == '}') {
            if (openings.empty()) return false;
            if (!matches(openings.top(), c)) return false;
            openings.pop();
        }
    }
    return openings.empty();
}

// stack menu loop
void stackMenu(Stack& s) {
    int choice = -1;
    while (choice != 0) {
        cout << endl << "--- STACK ---" << endl;
        s.print();
        cout << endl
            << "\t1. Push" << endl
            << "\t2. Pop" << endl
            << "\t3. Top" << endl
            << "\t4. Empty" << endl
            << "\t5. Size" << endl
            << "\t6. Check balanced delimiters" << endl
            << "\t0. Back to main menu" << endl << endl;
        choice = readChoice("Choice: ", 0, 6);
        cout << endl;

        if (choice == 1) {
            int value = readInt("Value: ");
            cout << endl << "Before:" << endl;
            s.print();
            s.push(value);
            cout << endl << "After:" << endl;
            s.print();
        }
        else if (choice == 2) {
            cout << endl << "Before:" << endl;
            s.print();
            try {
                s.pop();
            }
            catch (const underflow_error&) {
                cout << "STACK UNDERFLOW: cannot pop an empty stack." << endl;
            }
            cout << endl << "After:" << endl;
            s.print();
        }
        else if (choice == 3) {
            try {
                int value = s.top();
                cout << "Top = " << value << endl;
            }
            catch (const underflow_error&) {
                cout << "STACK UNDERFLOW: stack is empty." << endl;
            }
        }
        else if (choice == 4) {
            if (s.empty()) cout << "Stack is empty." << endl;
            else cout << "Stack is not empty." << endl;
        }
        else if (choice == 5) {
            cout << "Size = " << s.size() << endl;
        }
        else if (choice == 6) {
            string text;
            cout << "Enter an expression with no spaces: ";
            cin >> text;
            if (balanced(text)) cout << text << " is balanced." << endl;
            else cout << text << " is not balanced." << endl;
        }
    }
}


// shows queue from front to rear
void printQueue(queue<int> q) {
    cout << "\t" << "Queue:  index[value]: front -> ";
    if (q.empty()) cout << "(empty)";
    int i = 0;
    while (!q.empty()) {
        if (i > 0) cout << " - ";
        cout << i << "[" << q.front() << "]";
        q.pop();
        ++i;
    }
    cout << " <- rear" << endl;
    cout << "\t" << "size = " << i << ", Display Time Complexity: O(n), Auxiliary Space: O(n)" << endl;
}

// queue menu loop
void queueMenu(queue<int>& q) {
    int choice = -1;
    while (choice != 0) {
        cout << endl << "--- QUEUE ---" << endl;
        printQueue(q);
        cout << endl
            << "\t1. Enqueue" << endl
            << "\t2. Dequeue" << endl
            << "\t3. Front" << endl
            << "\t4. Back" << endl
            << "\t5. Empty" << endl
            << "\t6. Size" << endl
            << "\t0. Back to main menu" << endl << endl;
        choice = readChoice("Choice: ", 0, 6);
        cout << endl;

        if (choice == 1) {
            int value = readInt("Value: ");
            cout << endl << "Before:" << endl;
            printQueue(q);
            cout << "\tEnqueue Time Complexity: O(1), Auxiliary Space: O(1)" << endl;
            q.push(value);
            cout << endl << "After:" << endl;
            printQueue(q);
        }
        else if (choice == 2) {
            cout << endl << "Before:" << endl;
            printQueue(q);
            bool underflow = q.empty();
            if (!underflow) {
                cout << "\tDequeue Time Complexity: O(1), Auxiliary Space: O(1)" << endl;
                q.pop();
            }
            cout << endl << "After:" << endl;
            printQueue(q);
            if (underflow) {
                cout << endl
                    << "\t### Warning UNDERFLOW Detected! ###" << endl
                    << "\t### Warning UNDERFLOW Detected! ###" << endl
                    << "\t### Warning UNDERFLOW Detected! ###" << endl;
            }
        }
        else if (choice == 3) {
            if (q.empty()) cout << "QUEUE UNDERFLOW: queue is empty." << endl;
            else cout << "\tFront Time Complexity: O(1), Auxiliary Space: O(1)" << endl << "Front = " << q.front() << endl;
        }
        else if (choice == 4) {
            if (q.empty()) cout << "QUEUE UNDERFLOW: queue is empty." << endl;
            else cout << "\tBack Time Complexity: O(1), Auxiliary Space: O(1)" << endl << "Back = " << q.back() << endl;
        }
        else if (choice == 5) {
            if (q.empty()) cout << "Queue is empty." << endl;
            else cout << "Queue is not empty." << endl;
        }
        else if (choice == 6) {
            cout << "Size = " << q.size() << endl;
        }
    }
}