#include <iostream>
using namespace std;

const int SIZE = 13;
enum Status { EMPTY, OCCUPIED, DELETED };

class HashTable {
    int key[SIZE];
    Status status[SIZE];
    int collisions;

    int h1(int k) const { return k % SIZE; }
    int h2(int k) const { return 7 - (k % 7); }            // always 1..7, never 0
    int probe(int k, int i) const { return (h1(k) + i * h2(k)) % SIZE; }

    int findSlot(int k) const {
        for (int i = 0; i < SIZE; i++) {                   // at most SIZE probes
            int s = probe(k, i);
            if (status[s] == EMPTY) return -1;
            if (status[s] == OCCUPIED && key[s] == k) return s;
        }
        return -1;
    }

public:
    HashTable() : collisions(0) {
        for (int i = 0; i < SIZE; i++) { key[i] = 0; status[i] = EMPTY; }
    }

    void insert(int k) {
        int firstDeleted = -1, target = -1, hits = 0;
        for (int i = 0; i < SIZE; i++) {
            int s = probe(k, i);
            if (status[s] == OCCUPIED) {
                if (key[s] == k) {
                    cout << k << " is a duplicate (index " << s << "), rejected\n";
                    return;
                }
                hits++;                                    // occupied by another ID
            } else if (status[s] == DELETED) {
                if (firstDeleted == -1) firstDeleted = s;
            } else {
                target = s;
                break;
            }
        }
        if (firstDeleted != -1) target = firstDeleted;
        if (target == -1) {
            cout << "No available position for " << k << "\n";
            return;
        }
        key[target] = k;
        status[target] = OCCUPIED;
        collisions += hits;                                // counted only on success
        cout << k << " inserted at index " << target
             << " (collisions: " << hits << ")\n";
    }

    void search(int k) const {
        int s = findSlot(k);
        if (s == -1) cout << k << " not found\n";
        else cout << k << " found at index " << s << "\n";
    }

    void remove(int k) {
        int s = findSlot(k);
        if (s == -1) { cout << k << " not found, nothing removed\n"; return; }
        status[s] = DELETED;
        cout << k << " removed from index " << s << "\n";
    }

    void display() const {
        cout << "\nIndex  Status    ID\n";
        for (int i = 0; i < SIZE; i++) {
            cout << i << "\t";
            if (status[i] == OCCUPIED) cout << "OCCUPIED  " << key[i] << "\n";
            else if (status[i] == DELETED) cout << "DELETED   -\n";
            else cout << "EMPTY     -\n";
        }
        cout << "Total collisions: " << collisions << "\n";
    }
};

int main() {
    HashTable ht;
    for (int k : {18, 31, 44, 57, 70, 83, 96, 109}) ht.insert(k);
    ht.search(83);
    ht.search(120);
    ht.remove(44);
    ht.insert(135);
    ht.search(135);
    ht.search(44);
    ht.insert(148);
    ht.insert(83);
    ht.remove(57);
    ht.display();
}
