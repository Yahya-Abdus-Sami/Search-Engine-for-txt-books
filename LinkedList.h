#ifndef LINKEDLIST_H
#define LINKEDLIST_H

template <typename F>
struct node {
    F data;
    node<F>* next;
    node(const F& value, node<F>* nextNode = nullptr) : data(value), next(nextNode) {}
};

template <typename F>
class list {
public:
    node<F>* head;
    node<F>* tail;
    int count;

    list() {
        count = 0;
        head = nullptr;
        tail = nullptr;
    }

    ~list() {
        node<F>* temp;
        while (head != nullptr) {
            temp = head;
            head = head->next;
            delete temp;
        }
        tail = nullptr;
        count = 0;
    }

    list(const list&) = delete;
    list& operator=(const list&) = delete;

    void insert(const F& value) {
        node<F>* newNode = new node<F>(value);

        if (head == nullptr) {
            head = newNode;
            tail = newNode;
        }
        else {
            tail->next = newNode;
            tail = newNode;
        }
        count++;
    }

    node<F>* search(const F& value) const {
        node<F>* temp = head;

        while (temp != nullptr) {
            if (temp->data == value)
                return temp;
            temp = temp->next;
        }
        return nullptr;
    }

    bool remove(const F& value) {
        node<F>* temp = head;
        node<F>* prev = nullptr;
        while (temp != nullptr) {
            if (temp->data == value) {
                if (prev == nullptr)
                    head = temp->next;
                else
                    prev->next = temp->next;
                if (temp == tail)
                    tail = prev;
                delete temp;
                count--;
                if (head == nullptr)
                    tail = nullptr;
                return true;
            }
            prev = temp;
            temp = temp->next;
        }
        return false;
    }

    int size() const {
        return count;
    }

    bool empty() const {
        return count == 0;
    }
};

#endif