#include "HashTableChaining.h"
#include "HashFunctions.h"
#include <iostream>
#include <iomanip>
using namespace std;

HashTableChaining::HashTableChaining(int tableSize)
{
    table.resize(tableSize);        // tableSize empty chains
    count = 0;
}

// ============================ Q2 ============================
bool HashTableChaining::insert(int key)
{
    if (key < 0 || search(key))
        return false;
    int index = hashFunction(key, size());
    table[index].push_back(key);
    count++;
    return true;
}

bool HashTableChaining::search(int key) const
{
    if (key < 0)
        return false;
    int index = hashFunction(key, size());
    for (int k : table[index]) {
        if (k == key)
            return true;
    }
    return false;
}

int HashTableChaining::longestChain() const
{
    int longest = 0;
    for (const auto& chain : table) {
        if ((int)chain.size() > longest)
            longest = (int)chain.size();
    }
    return longest;
}

// ============================ Q7 ============================
bool HashTableChaining::remove(int key)
{
    if (!search(key))
        return false;
    int index = hashFunction(key, size());
    table[index].remove(key);
    count--;
    return true;
}

// ============================ given ============================
int HashTableChaining::size() const
{
    return (int)table.size();
}

int HashTableChaining::keyCount() const
{
    return count;
}

double HashTableChaining::loadFactor() const
{
    return (double)count / size();  // (double): no integer division
}

void HashTableChaining::printTable() const
{
    for (int i = 0; i < size(); i++) {
        cout << setw(4) << i << ":";
        bool first = true;
        for (int k : table[i]) {
            cout << (first ? " " : " -> ") << k;
            first = false;
        }
        cout << endl;
    }
}
