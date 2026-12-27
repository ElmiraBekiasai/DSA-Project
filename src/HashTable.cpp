#include "HashTable.hpp"

HashTable::HashTable()
{
    table_ = new DynamicList<Node *>[TABLE_SIZE];
}

HashTable::~HashTable()
{
    for (int i = 0; i < TABLE_SIZE; i++)
    {
        DynamicList<Node *>::Item *current = table_[i].head();
        while (current != nullptr)
        {
            delete current->value;
            current = current->next;
        }
    }
    delete[] table_;
}

void HashTable::insert(Node *node)
{
    int index = hash(node->number);
    table_[index].pushBack(node);
}

Node *HashTable::find(int number) const
{
    int index = hash(number);
    DynamicList<Node *>::Item *current = table_[index].head();

    while (current != nullptr)
    {
        if (current->value->number == number)
        {
            return current->value;
        }
        current = current->next;
    }
    return nullptr;
}

int HashTable::hash(int number) const
{
    int index = number % TABLE_SIZE;
    if (index < 0)
    {
        index += TABLE_SIZE;
    }
    return index;
}