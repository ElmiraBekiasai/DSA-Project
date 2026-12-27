#ifndef HASH_TABLE_HPP
#define HASH_TABLE_HPP

#include "Node.hpp"

class HashTable
{
public:
    HashTable();
    ~HashTable();

    HashTable(const HashTable &) = delete;
    HashTable &operator=(const HashTable &) = delete;

    void insert(Node *node);
    Node *find(int number) const;

private:
    int hash(int number) const;

    static const int TABLE_SIZE = 101;
    DynamicList<Node *> *table_;
};

#endif