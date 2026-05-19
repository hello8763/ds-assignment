#include <iostream>
#include <string>

using namespace std;

// ==========================================
// 1. GLOBAL DATA MODEL
// ==========================================

struct Node {
    int id;
    string name;
    double gpa;
    Node* next;
    Node* prev; // only  for Doubly Linked List support
};

// ==========================================
// 2. DATA STRUCTURE PLACEHOLDERS & CLASSES
// ==========================================

// --- SINGLY LINKED LIST ---
class SinglyLinkedList {
private:
    Node* head;
public:
    SinglyLinkedList() { head = nullptr; }

    ~SinglyLinkedList() {
        Node* current = head;
        while (current != nullptr) {
            Node* nextNode = current->next;
            delete current;
            current = nextNode;
        }
    }

    void insertStudent(int id, string name, double gpa) {
        Node* newNode = new Node();
        newNode->id = id;
        newNode->name = name;
        newNode->gpa = gpa;
        newNode->next = nullptr;

        if (head == nullptr) {
            head = newNode;
            cout << "Student added successfully as the first record.\n";
            return;
        }
        Node* temp = head;
        while (temp->next != nullptr) {
            temp = temp->next;
        }
        temp->next = newNode;
        cout << "Student added successfully.\n";
    }

    void deleteStudent(int id) {
        if (head == nullptr) {
            cout << "The list is empty. Nothing to delete.\n";
            return;
        }
        Node* temp = head;
        Node* prev = nullptr;

        if (temp != nullptr && temp->id == id) {
            head = temp->next;
            delete temp;
            cout << "Record with ID " << id << " deleted successfully.\n";
            return;
        }
        while (temp != nullptr && temp->id != id) {
            prev = temp;
            temp = temp->next;
        }
        if (temp == nullptr) {
            cout << "Record with ID " << id << " not found.\n";
            return;
        }
        prev->next = temp->next;
        delete temp;
        cout << "Record with ID " << id << " deleted successfully.\n";
    }

    Node* searchStudent(int id) {
        Node* current = head;
        while (current != nullptr) {
            if (current->id == id) return current;
            current = current->next;
        }
        return nullptr;
    }

    void displayAll() {
        if (head == nullptr) {
            cout << "\n--- No Student Records Found ---\n";
            return;
        }
        cout << "\n--- Student Records (Singly Linked List) ---\n";
        Node* current = head;
        while (current != nullptr) {
            cout << "ID: " << current->id << " | Name: " << current->name << " | GPA: " << current->gpa << "\n";
            current = current->next;
        }
        cout << "-------------------------------------------\n";
    }

    void sortByBubble() {
        if (head == nullptr || head->next == nullptr) return;
        bool swapped;
        Node* ptr1;
        Node* lptr = nullptr;
        do {
            swapped = false;
            ptr1 = head;
            while (ptr1->next != lptr) {
                if (ptr1->id > ptr1->next->id) {
                    swap(ptr1->id, ptr1->next->id);
                    swap(ptr1->name, ptr1->next->name);
                    swap(ptr1->gpa, ptr1->next->gpa);
                    swapped = true;
                }
                ptr1 = ptr1->next;
            }
            lptr = ptr1;
        } while (swapped);
        cout << "Sorted using Bubble Sort successfully.\n";
    }

    void sortBySelection() {
        if (head == nullptr || head->next == nullptr) return;
        Node* current = head;
        while (current != nullptr) {
            Node* minNode = current;
            Node* nextNode = current->next;
            while (nextNode != nullptr) {
                if (nextNode->id < minNode->id) minNode = nextNode;
                nextNode = nextNode->next;
            }
            if (minNode != current) {
                swap(current->id, minNode->id);
                swap(current->name, minNode->name);
                swap(current->gpa, minNode->gpa);
            }
            current = current->next;
        }
        cout << "Sorted using Selection Sort successfully.\n";
    }

    void sortByInsertion() {
        if (head == nullptr || head->next == nullptr) return;
        Node* sortedList = nullptr;
        Node* current = head;
        while (current != nullptr) {
            Node* nextNode = current->next;
            if (sortedList == nullptr || sortedList->id >= current->id) {
                current->next = sortedList;
                sortedList = current;
            }
            else {
                Node* search = sortedList;
                while (search->next != nullptr && search->next->id < current->id) {
                    search = search->next;
                }
                current->next = search->next;
                search->next = current;
            }
            current = nextNode;
        }
        head = sortedList;
        cout << "Sorted using Insertion Sort successfully.\n";
    }
};

// --- DOUBLY LINKED LIST PLACEHOLDER ---
// ==========================================
// 2. DOUBLY LINKED LIST CLASS IMPLEMENTATION
// ==========================================
class DoublyLinkedList {
private:
    Node* head;
    Node* tail; // Tracks the end of the list to make tail operations O(1)

public:
    DoublyLinkedList() {
        head = nullptr;
        tail = nullptr;
    }

    // Destructor to prevent memory leaks by clearing the heap memory
    ~DoublyLinkedList() {
        Node* current = head;
        while (current != nullptr) {
            Node* nextNode = current->next;
            delete current;
            current = nextNode;
        }
    }

    // Operation: Insertion (Appends a student record to the tail)
    void insertStudent(int id, string name, double gpa) {
        Node* newNode = new Node();
        newNode->id = id;
        newNode->name = name;
        newNode->gpa = gpa;
        newNode->next = nullptr;
        newNode->prev = nullptr;

        if (head == nullptr) {
            head = newNode;
            tail = newNode;
            cout << "Student added successfully as the first record.\n";
            return;
        }

        tail->next = newNode;
        newNode->prev = tail;
        tail = newNode; // Move the tail tracker forward
        cout << "Student added successfully.\n";
    }

    // Operation: Deletion (Removes a student record by ID, resetting both forward/backward links)
    void deleteStudent(int id) {
        if (head == nullptr) {
            cout << "The list is empty. Nothing to delete.\n";
            return;
        }

        Node* temp = head;

        // Search for the node containing the targeted ID
        while (temp != nullptr && temp->id != id) {
            temp = temp->next;
        }

        if (temp == nullptr) {
            cout << "Record with ID " << id << " not found.\n";
            return;
        }

        // Case A: The node to delete is the head node
        if (temp == head) {
            head = head->next;
            if (head != nullptr) {
                head->prev = nullptr;
            }
            else {
                tail = nullptr; // List became completely empty
            }
        }
        // Case B: The node to delete is the tail node
        else if (temp == tail) {
            tail = tail->prev;
            tail->next = nullptr;
        }
        // Case C: The node to delete is in the middle of the list
        else {
            temp->prev->next = temp->next;
            temp->next->prev = temp->prev;
        }

        delete temp;
        cout << "Record with ID " << id << " deleted successfully.\n";
    }

    // Operation: Search
    Node* searchStudent(int id) {
        Node* current = head;
        while (current != nullptr) {
            if (current->id == id) return current;
            current = current->next;
        }
        return nullptr;
    }

    // Operation: Traversal / Display (Supports both forward printing and reverse validation)
    void displayAll() {
        if (head == nullptr) {
            cout << "\n--- No Student Records Found ---\n";
            return;
        }
        cout << "\n--- Student Records (Doubly Linked List Forward) ---\n";
        Node* current = head;
        while (current != nullptr) {
            cout << "ID: " << current->id << " | Name: " << current->name << " | GPA: " << current->gpa << "\n";
            current = current->next;
        }
        cout << "---------------------------------------------\n";
    }

    // Sorting Method 1: Bubble Sort (Swaps data payloads)
    void sortByBubble() {
        if (head == nullptr || head->next == nullptr) return;

        bool swapped;
        Node* ptr1;
        Node* lptr = nullptr;

        do {
            swapped = false;
            ptr1 = head;

            while (ptr1->next != lptr) {
                if (ptr1->id > ptr1->next->id) {
                    swap(ptr1->id, ptr1->next->id);
                    swap(ptr1->name, ptr1->next->name);
                    swap(ptr1->gpa, ptr1->next->gpa);
                    swapped = true;
                }
                ptr1 = ptr1->next;
            }
            lptr = ptr1;
        } while (swapped);
        cout << "Sorted using Bubble Sort successfully.\n";
    }

    // Sorting Method 2: Selection Sort (Swaps data payloads)
    void sortBySelection() {
        if (head == nullptr || head->next == nullptr) return;

        Node* current = head;
        while (current != nullptr) {
            Node* minNode = current;
            Node* nextNode = current->next;

            while (nextNode != nullptr) {
                if (nextNode->id < minNode->id) {
                    minNode = nextNode;
                }
                nextNode = nextNode->next;
            }

            if (minNode != current) {
                swap(current->id, minNode->id);
                swap(current->name, minNode->name);
                swap(current->gpa, minNode->gpa);
            }
            current = current->next;
        }
        cout << "Sorted using Selection Sort successfully.\n";
    }

    // Sorting Method 3: Insertion Sort (Reconstructs structural pointer links)
    void sortByInsertion() {
        if (head == nullptr || head->next == nullptr) return;

        Node* sortedList = nullptr;
        Node* current = head;

        while (current != nullptr) {
            Node* nextNode = current->next; // Save pointer to the next node

            // Unlink current node entirely to safely manipulate its pointers
            current->next = nullptr;
            current->prev = nullptr;

            // Case A: Insert at the beginning of our new sorted sublist structure
            if (sortedList == nullptr || sortedList->id >= current->id) {
                current->next = sortedList;
                if (sortedList != nullptr) {
                    sortedList->prev = current;
                }
                sortedList = current;
            }
            // Case B: Search for correct position inside the sorted sequence
            else {
                Node* search = sortedList;
                while (search->next != nullptr && search->next->id < current->id) {
                    search = search->next;
                }
                current->next = search->next;
                if (search->next != nullptr) {
                    search->next->prev = current;
                }
                search->next = current;
                current->prev = search;
            }

            current = nextNode;
        }

        // Remap class head and reset tail tracker
        head = sortedList;
        Node* temp = head;
        while (temp != nullptr && temp->next != nullptr) {
            temp = temp->next;
        }
        tail = temp;

        cout << "Sorted using Insertion Sort successfully.\n";
    }
};

// ==========================================
// 2. STACK CLASS IMPLEMENTATION
// ==========================================


class StudentStack {
private:
    Node* top; // Points to the top node of the stack

public:
    StudentStack() {
        top = nullptr;
    }

    // Destructor to clear memory when the stack is destroyed
    ~StudentStack() {
        while (top != nullptr) {
            Node* temp = top;
            top = top->next;
            delete temp;
        }
    }

    // Operation: Push (Inserts a student record at the top of the stack)
    void pushStudent(int id, string name, double gpa) {
        Node* newNode = new Node();
        newNode->id = id;
        newNode->name = name;
        newNode->gpa = gpa;

        // New node points to the current top, then becomes the new top
        newNode->next = top;
        top = newNode;
        cout << "Student record pushed onto the stack successfully.\n";
    }

    // Operation: Pop (Deletes the top student record)
    void popStudent() {
        if (top == nullptr) {
            cout << "Stack Underflow! The stack is empty.\n";
            return;
        }
        Node* temp = top;
        top = top->next; // Move top tracker down
        cout << "Popped record -> ID: " << temp->id << " | Name: " << temp->name << " deleted successfully.\n";
        delete temp;
    }

    // Operation: Peek (Displays the top record without deleting it)
    void peekTop() {
        if (top == nullptr) {
            cout << "The stack is empty. Nothing at the top.\n";
            return;
        }
        cout << "\n--- Top Stack Record ---\n";
        cout << "ID: " << top->id << " | Name: " << top->name << " | GPA: " << top->gpa << "\n";
        cout << "------------------------\n";
    }

    // Operation: Search (Finds a student by ID in the stack)
    Node* searchStudent(int id) {
        Node* current = top;
        while (current != nullptr) {
            if (current->id == id) return current;
            current = current->next;
        }
        return nullptr;
    }

    // Operation: Traversal / Display (Displays records from top to bottom)
    void displayAll() {
        if (top == nullptr) {
            cout << "\n--- No Student Records Found in Stack ---\n";
            return;
        }
        cout << "\n--- Student Records (Stack: Top to Bottom) ---\n";
        Node* current = top;
        while (current != nullptr) {
            cout << "ID: " << current->id << " | Name: " << current->name << " | GPA: " << current->gpa << "\n";
            current = current->next;
        }
        cout << "---------------------------------------------\n";
    }

    // Helper method to copy stack elements into an array for internal sorting
    int getElementsArray(Node**& arr) {
        int count = 0;
        Node* current = top;
        while (current != nullptr) {
            count++;
            current = current->next;
        }
        if (count == 0) return 0;

        arr = new Node * [count];
        current = top;
        for (int i = 0; i < count; i++) {
            arr[i] = current;
            current = current->next;
        }
        return count;
    }

    // Rebuilds the stack structure links using the sorted array positions
    void rebuildFromSortedArray(Node** arr, int count) {
        if (count == 0) {
            top = nullptr;
            return;
        }
        top = arr[0];
        for (int i = 0; i < count - 1; i++) {
            arr[i]->next = arr[i + 1];
        }
        arr[count - 1]->next = nullptr;
        delete[] arr;
    }

    // Sorting Method 1: Bubble Sort
    void sortByBubble() {
        Node** arr = nullptr;
        int count = getElementsArray(arr);
        if (count <= 1) return;

        bool swapped;
        do {
            swapped = false;
            for (int i = 0; i < count - 1; i++) {
                if (arr[i]->id > arr[i + 1]->id) {
                    swap(arr[i], arr[i + 1]);
                    swapped = true;
                }
            }
        } while (swapped);

        rebuildFromSortedArray(arr, count);
        cout << "Stack records sorted using Bubble Sort successfully.\n";
    }

    // Sorting Method 2: Selection Sort
    void sortBySelection() {
        Node** arr = nullptr;
        int count = getElementsArray(arr);
        if (count <= 1) return;

        for (int i = 0; i < count - 1; i++) {
            int minIdx = i;
            for (int j = i + 1; j < count; j++) {
                if (arr[j]->id < arr[minIdx]->id) {
                    minIdx = j;
                }
            }
            if (minIdx != i) {
                swap(arr[i], arr[minIdx]);
            }
        }

        rebuildFromSortedArray(arr, count);
        cout << "Stack records sorted using Selection Sort successfully.\n";
    }

    // Sorting Method 3: Insertion Sort
    void sortByInsertion() {
        Node** arr = nullptr;
        int count = getElementsArray(arr);
        if (count <= 1) return;

        for (int i = 1; i < count; i++) {
            Node* key = arr[i];
            int j = i - 1;
            while (j >= 0 && arr[j]->id > key->id) {
                arr[j + 1] = arr[j];
                j--;
            }
            arr[j + 1] = key;
        }

        rebuildFromSortedArray(arr, count);
        cout << "Stack records sorted using Insertion Sort successfully.\n";
    }
};
// --- QUEUE PLACEHOLDER ---


class StudentQueue {
public:
    void displayMenu() {
        cout << "\n[Future Implementation] Queue (FIFO) active.\n";
    }
};

// --- TREE PLACEHOLDER ---
class StudentTree {
public:
    void displayMenu() {
        cout << "\n[Future Implementation] Binary Search Tree active.\n";
    }
};


// ==========================================
// 3. NAVIGATION SUB-MENUS
// ==========================================

void handleSinglyLinkedList(SinglyLinkedList& sll) {
    int choice;
    while (true) {
        cout << "\n--- Single Linked List Operations ---\n";
        cout << "1. Insert Student Record\n";
        cout << "2. Delete Student Record\n";
        cout << "3. Search Student Record\n";
        cout << "4. Display All Records\n";
        cout << "5. Sort Records Menu\n";
        cout << "6. Return to Main Menu\n";
        cout << "Enter your choice: ";
        cin >> choice;

        if (choice == 6) break;

        int id;
        string name;
        double gpa;
        Node* searchResult = nullptr;
        int sortChoice;

        switch (choice) {
        case 1:
            cout << "Enter Student ID: "; cin >> id;
            cin.ignore();
            cout << "Enter Student Name: "; getline(cin, name);
            cout << "Enter Student GPA: "; cin >> gpa;
            sll.insertStudent(id, name, gpa);
            break;
        case 2:
            cout << "Enter Student ID to delete: "; cin >> id;
            sll.deleteStudent(id);
            break;
        case 3:
            cout << "Enter Student ID to search: "; cin >> id;
            searchResult = sll.searchStudent(id);
            if (searchResult != nullptr) {
                cout << "Found -> ID: " << searchResult->id << " | Name: " << searchResult->name << " | GPA: " << searchResult->gpa << "\n";
            }
            else {
                cout << "Record not found.\n";
            }
            break;
        case 4:
            sll.displayAll();
            break;
        case 5:
            cout << "\n-- Select Sorting Method --\n";
            cout << "1. Bubble Sort\n2. Selection Sort\n3. Insertion Sort\nEnter Choice: ";
            cin >> sortChoice;
            if (sortChoice == 1) sll.sortByBubble();
            else if (sortChoice == 2) sll.sortBySelection();
            else if (sortChoice == 3) sll.sortByInsertion();
            else cout << "Invalid choice.\n";
            sll.displayAll();
            break;
        default:
            cout << "Invalid operation choice.\n";
        }
    }
}
// ==========================================
// 3. NAVIGATION SUB-MENUS
// ==========================================
void handleDoublyLinkedList(DoublyLinkedList& dll) {
    int choice;
    while (true) {
        cout << "\n--- Doubly Linked List Operations ---\n";
        cout << "1. Insert Student Record\n";
        cout << "2. Delete Student Record\n";
        cout << "3. Search Student Record\n";
        cout << "4. Display All Records\n";
        cout << "5. Sort Records Menu\n";
        cout << "6. Return to Main Menu\n";
        cout << "Enter your choice: ";
        cin >> choice;

        if (choice == 6) break;

        int id;
        string name;
        double gpa;
        Node* searchResult = nullptr;
        int sortChoice;

        switch (choice) {
        case 1:
            cout << "Enter Student ID: "; cin >> id;
            cin.ignore();
            cout << "Enter Student Name: "; getline(cin, name);
            cout << "Enter Student GPA: "; cin >> gpa;
            dll.insertStudent(id, name, gpa);
            break;
        case 2:
            cout << "Enter Student ID to delete: "; cin >> id;
            dll.deleteStudent(id);
            break;
        case 3:
            cout << "Enter Student ID to search: "; cin >> id;
            searchResult = dll.searchStudent(id);
            if (searchResult != nullptr) {
                cout << "Found -> ID: " << searchResult->id << " | Name: " << searchResult->name << " | GPA: " << searchResult->gpa << "\n";
            }
            else {
                cout << "Record not found.\n";
            }
            break;
        case 4:
            dll.displayAll();
            break;
        case 5:
            cout << "\n-- Select Sorting Method --\n";
            cout << "1. Bubble Sort\n2. Selection Sort\n3. Insertion Sort\nEnter Choice: ";
            cin >> sortChoice;
            if (sortChoice == 1) dll.sortByBubble();
            else if (sortChoice == 2) dll.sortBySelection();
            else if (sortChoice == 3) dll.sortByInsertion();
            else cout << "Invalid choice.\n";
            dll.displayAll();
            break;
        default:
            cout << "Invalid operation choice.\n";
        }
    }
}
// ==========================================
// 3. NAVIGATION SUB-MENUS
// ==========================================
void handleStack(StudentStack& st) {
    int choice;
    while (true) {
        cout << "\n--- Stack Operations ---\n";
        cout << "1. Push Student Record (Insertion)\n";
        cout << "2. Pop Student Record (Deletion)\n";
        cout << "3. Peek Top Record\n";
        cout << "4. Search Student Record\n";
        cout << "5. Display All Records\n";
        cout << "6. Sort Records Menu\n";
        cout << "7. Return to Main Menu\n";
        cout << "Enter your choice: ";
        cin >> choice;

        if (choice == 7) break;

        int id;
        string name;
        double gpa;
        Node* searchResult = nullptr;
        int sortChoice;

        switch (choice) {
        case 1:
            cout << "Enter Student ID: "; cin >> id;
            cin.ignore();
            cout << "Enter Student Name: "; getline(cin, name);
            cout << "Enter Student GPA: "; cin >> gpa;
            st.pushStudent(id, name, gpa);
            break;
        case 2:
            st.popStudent();
            break;
        case 3:
            st.peekTop();
            break;
        case 4:
            cout << "Enter Student ID to search: "; cin >> id;
            searchResult = st.searchStudent(id);
            if (searchResult != nullptr) {
                cout << "Found in Stack -> ID: " << searchResult->id << " | Name: " << searchResult->name << " | GPA: " << searchResult->gpa << "\n";
            }
            else {
                cout << "Record not found in stack.\n";
            }
            break;
        case 5:
            st.displayAll();
            break;
        case 6:
            cout << "\n-- Select Sorting Method --\n";
            cout << "1. Bubble Sort\n2. Selection Sort\n3. Insertion Sort\nEnter Choice: ";
            cin >> sortChoice;
            if (sortChoice == 1) st.sortByBubble();
            else if (sortChoice == 2) st.sortBySelection();
            else if (sortChoice == 3) st.sortByInsertion();
            else cout << "Invalid choice.\n";
            st.displayAll();
            break;
        default:
            cout << "Invalid operation choice.\n";
        }
    }
}
// ==========================================
// 4. MAIN PROGRAM INTERFACE
// ==========================================
// ==========================================
// 4. MAIN PROGRAM INTERFACE
// ==========================================
// ==========================================
// 4. MAIN PROGRAM INTERFACE
// ==========================================
int main() {
    // Instantiate all components in the primary execution scope
    SinglyLinkedList sll;
    DoublyLinkedList dll;
    StudentStack st;
    StudentQueue q;
    StudentTree tree;

    int structureChoice;

    while (true) {
        cout << "\n===== STUDENT INFORMATION MANAGEMENT SYSTEM =====\n";
        cout << "Select a Data Structure to operate on:\n";
        cout << "1. Single Linked List\n";
        cout << "2. Doubly Linked List\n";
        cout << "3. Stack\n";
        cout << "4. Queue\n";
        cout << "5. Tree\n";
        cout << "6. Exit Program\n";
        cout << "Enter your choice (1-6): ";
        cin >> structureChoice;

        if (structureChoice == 6) {
            cout << "\nExiting Program. Good bye!\n";
            break;
        }

        switch (structureChoice) {
        case 1:
            handleSinglyLinkedList(sll);
            break;
        case 2:
            handleDoublyLinkedList(dll);
            break;
        case 3:
            handleStack(st); // Now fully operational!
            break;
        case 4:
            q.displayMenu();
            break;
        case 5:
            tree.displayMenu();
            break;
        default:
            cout << "Invalid choice! Please pick an option between 1 and 6.\n";
        }
    }

    return 0;
}