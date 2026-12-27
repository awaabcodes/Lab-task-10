#include <iostream>
using namespace std;

const int SIZE = 11;
enum Status { EMPTY, OCCUPIED, DELETED };

class HashTable {
    int key[SIZE];
    Status status[SIZE];

    int probe(int k, int i) const { return (k % SIZE + i * i) % SIZE; }

    // Returns the slot holding k, or -1
    int findSlot(int k) const {
        for (int i = 0; i < SIZE; i++) {
            int s = probe(k, i);
            if (status[s] == EMPTY) return -1;             // k was never placed further on
            if (status[s] == OCCUPIED && key[s] == k) return s;
        }                                                  // DELETED: keep going
        return -1;
    }

public:
    HashTable() {
        for (int i = 0; i < SIZE; i++) { key[i] = 0; status[i] = EMPTY; }
    }

    void insert(int k) {
        int firstDeleted = -1, target = -1;
        for (int i = 0; i < SIZE; i++) {
            int s = probe(k, i);
            if (status[s] == OCCUPIED) {
                if (key[s] == k) {
                    cout << k << " is a duplicate (index " << s << "), rejected\n";
                    return;
                }
            } else if (status[s] == DELETED) {
                if (firstDeleted == -1) firstDeleted = s;  // remember, keep checking
            } else {
                target = s;
                break;
            }
        }
        if (firstDeleted != -1) target = firstDeleted;     // reuse deleted slot
        if (target == -1) {
            cout << "No available position for " << k << "\n";
            return;
        }
        key[target] = k;
        status[target] = OCCUPIED;
        cout << k << " inserted at index " << target << "\n";
    }

    void search(int k) const {
        int s = findSlot(k);
        if (s == -1) cout << k << " not found\n";
        else cout << k << " found at index " << s << "\n";
    }

    void remove(int k) {
        int s = findSlot(k);
        if (s == -1) { cout << k << " not found, nothing removed\n"; return; }
        status[s] = DELETED;                               // tombstone, not EMPTY
        cout << k << " removed from index " << s << "\n";
    }

    void display() const {
        cout << "\nIndex  Status    Code\n";
        for (int i = 0; i < SIZE; i++) {
            cout << i << "\t";
            if (status[i] == OCCUPIED) cout << "OCCUPIED  " << key[i] << "\n";
            else if (status[i] == DELETED) cout << "DELETED   -\n";
            else cout << "EMPTY     -\n";
        }
    }
};

int main() {
    HashTable ht;
    for (int k : {22, 33, 44, 55, 66, 77}) ht.insert(k);
    ht.search(55);
    ht.search(77);
    ht.remove(33);
    ht.search(66);
    ht.insert(88);
    ht.insert(55);
    ht.remove(44);
    ht.insert(99);
    ht.display();
}
