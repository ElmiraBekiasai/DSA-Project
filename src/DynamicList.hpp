#ifndef DYNAMIC_LIST_HPP
#define DYNAMIC_LIST_HPP

template <typename T>
class DynamicList
{
public:
    struct Item
    {
        T value;
        Item *next;
    };

    DynamicList() = default;
    ~DynamicList();

    DynamicList(const DynamicList &) = delete;
    DynamicList &operator=(const DynamicList &) = delete;

    void pushBack(const T &value);
    int size() const;
    bool isEmpty() const;
    Item *head() const;
    void clear();

    template <typename Pred>
    bool removeFirstIf(Pred pred);

private:
    Item *head_ = nullptr;
    Item *tail_ = nullptr;
    int size_ = 0;
};

template <typename T>
DynamicList<T>::~DynamicList()
{
    clear();
}

template <typename T>
void DynamicList<T>::pushBack(const T &value)
{
    Item *NewNode = new Item;
    NewNode->value = value;
    NewNode->next = nullptr;
    if (this->isEmpty())
    {
        head_ = NewNode;
        tail_ = NewNode;
        size_ = 1;
    }
    else
    {
        tail_->next = NewNode;
        tail_ = NewNode;
        size_++;
    }
}

template <typename T>
int DynamicList<T>::size() const
{
    return size_;
}

template <typename T>
bool DynamicList<T>::isEmpty() const
{
    return size_ == 0;
}

template <typename T>
typename DynamicList<T>::Item *DynamicList<T>::head() const
{
    return head_;
}

template <typename T>
void DynamicList<T>::clear()
{
    Item *current = head_;
    while (current != nullptr)
    {
        Item *nextItem = current->next;
        delete current;
        current = nextItem;
    }
    head_ = nullptr;
    tail_ = nullptr;
    size_ = 0;
}

template <typename T>
template <typename Pred>
bool DynamicList<T>::removeFirstIf(Pred pred)
{
    Item *previous = nullptr;
    Item *current = head_;

    while (current != nullptr)
    {
        if (pred(current->value))
        {
            if (previous == nullptr)
            {
                head_ = current->next;
            }
            else
            {
                previous->next = current->next;
            }

            if (current == tail_)
            {
                tail_ = previous;
            }

            delete current;
            size_--;
            return true;
        }
        previous = current;
        current = current->next;
    }
    return false;
}

#endif