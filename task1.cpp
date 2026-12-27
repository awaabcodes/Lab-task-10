#include <iostream>
#include <string>
using namespace std;

const int SIZE = 10;

// One application record; 'next' links records that share an index
struct Node {
    int appNo;
    string name;
    Node* next;
};

class HashTable {
    Node* table[SIZE];

    int hashIndex(int key) const { return key % SIZE; }   // division method

    Node* find(int appNo) const {
        Node* curr = table[hashIndex(appNo)];
        while (curr != nullptr && curr->appNo != appNo) curr = curr->next;
        return curr;
    }

public:
    HashTable() {
        for (int i = 0; i < SIZE; i++) table[i] = nullptr;
    }

    ~HashTable() {
        for (int i = 0; i < SIZE; i++) {
            while (table[i] != nullptr) {
                Node* temp = table[i];
                table[i] = temp->next;
                delete temp;
            }
        }
    }

    void insert(int appNo, const string& name) {
        if (find(appNo) != nullptr) {                      // duplicate check
            cout << appNo << " already exists, not inserted\n";
            return;
        }
        Node* node = new Node{appNo, name, nullptr};
        int i = hashIndex(appNo);
        if (table[i] == nullptr) {
            table[i] = node;
            return;
        }
        Node* curr = table[i];
        while (curr->next != nullptr) curr = curr->next;   // append at tail
        curr->next = node;
    }

    void search(int appNo) const {
        Node* found = find(appNo);
        if (found)
            cout << "Found: " << found->appNo << " - " << found->name
                 << " (index " << hashIndex(appNo) << ")\n";
        else
            cout << appNo << " not found\n";
    }

    void remove(int appNo) {
        int i = hashIndex(appNo);
        Node* curr = table[i];
        Node* prev = nullptr;
        while (curr != nullptr && curr->appNo != appNo) {
            prev = curr;
            curr = curr->next;
        }
        if (curr == nullptr) {
            cout << appNo << " not found, nothing removed\n";
            return;
        }
        if (prev == nullptr) table[i] = curr->next;        // first node
        else prev->next = curr->next;                      // middle or last node
        delete curr;
        cout << appNo << " removed\n";
    }

    void display() const {
        for (int i = 0; i < SIZE; i++) {
            cout << "[" << i << "] ";
            for (Node* c = table[i]; c != nullptr; c = c->next)
                cout << "(" << c->appNo << ", " << c->name << ") -> ";
            cout << "NULL\n";
        }
    }
};

int main() {
    HashTable ht;
    int ids[] = {27, 37, 17, 42, 52, 62, 34, 44, 54, 24};
    string names[] = {"Ali", "Sara", "Ahmed", "Hina", "Zain",
                      "Ayesha", "Usman", "Fatima", "Hamza", "Maryam"};
    for (int i = 0; i < 10; i++) ht.insert(ids[i], names[i]);

    ht.search(62);
    ht.search(72);
    ht.remove(27);
    ht.remove(54);
    ht.insert(47, "Daniyal");
    ht.search(37);
    ht.search(54);
    ht.search(47);
    ht.display();
}
