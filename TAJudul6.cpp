#include <iostream>
#include <string>
using namespace std;

const int SIZE = 10;

enum SlotState { EMPTY, OCCUPIED, DELETED }; 

struct Entry {
    string name;    
    int stock;    
    SlotState state;
};

int hashFunction(const string &key) {
    long h = 0;
    for (char c : key) {
        h = h * 31 + (unsigned char)c;
    }
    return (int)((h % SIZE + SIZE) % SIZE);
}

void initTable(Entry table[]) {
    for (int i = 0; i < SIZE; ++i) {
        table[i].state = EMPTY;
        table[i].name = "";
        table[i].stock = 0;
    }
}

bool insert(Entry table[], const string &name, int stock) {
    int idx = hashFunction(name);
    int firstDeleted = -1;

    for (int step = 0; step < SIZE; ++step) {
        int i = (idx + step) % SIZE;

        if (table[i].state == OCCUPIED) {
            if (table[i].name == name) {    
                table[i].stock = stock; 
                return true;
            }
        } else if (table[i].state == DELETED) {
            if (firstDeleted == -1) firstDeleted = i;
        } else { 
            int target = (firstDeleted != -1) ? firstDeleted : i;
            table[target].name = name;
            table[target].stock = stock;
            table[target].state = OCCUPIED;
            return true;
        }
    }

    if (firstDeleted != -1) {
        table[firstDeleted].name = name;
        table[firstDeleted].stock = stock;
        table[firstDeleted].state = OCCUPIED;
        return true;
    }
    return false;
}

Entry* search(Entry table[], const string &name) {
    int idx = hashFunction(name);

    for (int step = 0; step < SIZE; ++step) {
        int i = (idx + step) % SIZE;

        if (table[i].state == EMPTY) {
            return nullptr; 
        }
        if (table[i].state == OCCUPIED && table[i].name == name) {
            return &table[i];
        }
    }
    return nullptr;
}

bool removeKey(Entry table[], const string &name) {
    Entry* e = search(table, name);
    if (!e) return false;
    e->state = DELETED;
    return true;
}

void display(Entry table[]) {
    cout << "\nIsi Hash Table (Nama Obat, Stok):\n";
    for (int i = 0; i < SIZE; ++i) {
        cout << i << ": ";
        if (table[i].state == EMPTY) cout << "EMPTY\n";
        else if (table[i].state == DELETED) cout << "DELETED\n";
        else cout << "(" << table[i].name << ", " << table[i].stock << ")\n";
    }
}

int main() {
    Entry table[SIZE];
    initTable(table);

    insert(table, "Paracetamol", 50);
    insert(table, "Amoxicillin", 30);

    display(table);

    Entry* res = search(table, "Amoxicillin");
    if (res) cout << "\nAmoxicillin ditemukan. Stok = " << res->stock << "\n";
    else cout << "\nAmoxicillin tidak ditemukan\n";

    removeKey(table, "Amoxicillin");
    cout << "\nSetelah menghapus Amoxicillin:\n";
    display(table);

    return 0;
}