// ARCHIVED: Original combined Linked List + Hash Table implementation.
// Kept for reference only. Active code no longer uses the HashTable.

#ifndef LINKEDLIST_HASHTABLE_H
#define LINKEDLIST_HASHTABLE_H

#include <iostream>
#include <string>
#include <functional>
#include <cstddef>
#include <utility>

using namespace std;
static const size_t HASH_SIZE = 20011;

template <typename F>
struct node {
    F data;
    node<F>* next;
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
        node<F>* newNode = new node<F>;
        newNode->data = value;
        newNode->next = nullptr;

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

template <typename K, typename V>
struct HashNode {
    K key;
    V value;
    HashNode<K, V>* next;

    HashNode(const K& k, const V& v) : key(k), value(v), next(nullptr) {}
    HashNode(const K& k, V&& v) : key(k), value(std::move(v)), next(nullptr) {}
};

template <typename K, typename V>
class HashTable {
private:
    HashNode<K, V>** buckets;
    size_t bucketCount;
    size_t itemCount;

    size_t bucketIndex(const K& key) const {
        return std::hash<K>{}(key) % bucketCount;
    }

public:
    explicit HashTable(size_t initialBucketCount = HASH_SIZE) {
        bucketCount = initialBucketCount;
        itemCount = 0;
        buckets = new HashNode<K, V>*[bucketCount];
        for (size_t i = 0; i < bucketCount; i++) {
            buckets[i] = nullptr;
        }
    }

    ~HashTable() {
        clear();
        delete[] buckets;
        buckets = nullptr;
    }

    HashTable(const HashTable&) = delete;
    HashTable& operator=(const HashTable&) = delete;

    V* find(const K& key) {
        size_t idx = bucketIndex(key);
        HashNode<K, V>* cur = buckets[idx];
        while (cur != nullptr) {
            if (cur->key == key)
                return &cur->value;
            cur = cur->next;
        }
        return nullptr;
    }

    const V* find(const K& key) const {
        size_t idx = bucketIndex(key);
        HashNode<K, V>* cur = buckets[idx];
        while (cur != nullptr) {
            if (cur->key == key)
                return &cur->value;
            cur = cur->next;
        }
        return nullptr;
    }

    bool contains(const K& key) const {
        return find(key) != nullptr;
    }

    V& insertOrGet(const K& key) {
        size_t idx = bucketIndex(key);
        HashNode<K, V>* cur = buckets[idx];
        while (cur != nullptr) {
            if (cur->key == key)
                return cur->value;
            cur = cur->next;
        }

        HashNode<K, V>* newNode = new HashNode<K, V>(key, V());
        newNode->next = buckets[idx];
        buckets[idx] = newNode;
        itemCount++;
        return newNode->value;
    }

    V& insertOrGet(const K& key, const V& defaultValue) {
        size_t idx = bucketIndex(key);
        HashNode<K, V>* cur = buckets[idx];
        while (cur != nullptr) {
            if (cur->key == key)
                return cur->value;
            cur = cur->next;
        }

        HashNode<K, V>* newNode = new HashNode<K, V>(key, defaultValue);
        newNode->next = buckets[idx];
        buckets[idx] = newNode;
        itemCount++;
        return newNode->value;
    }

    V& insertOrGet(const K& key, V&& defaultValue) {
        size_t idx = bucketIndex(key);
        HashNode<K, V>* cur = buckets[idx];
        while (cur != nullptr) {
            if (cur->key == key)
                return cur->value;
            cur = cur->next;
        }

        HashNode<K, V>* newNode = new HashNode<K, V>(key, std::move(defaultValue));
        newNode->next = buckets[idx];
        buckets[idx] = newNode;
        itemCount++;
        return newNode->value;
    }

    bool put(const K& key, const V& value) {
        size_t idx = bucketIndex(key);
        HashNode<K, V>* cur = buckets[idx];
        while (cur != nullptr) {
            if (cur->key == key) {
                cur->value = value;
                return false; // key existed, value updated
            }
            cur = cur->next;
        }

        HashNode<K, V>* newNode = new HashNode<K, V>(key, value);
        newNode->next = buckets[idx];
        buckets[idx] = newNode;
        itemCount++;
        return true; // new key inserted
    }

    bool remove(const K& key) {
        size_t idx = bucketIndex(key);
        HashNode<K, V>* cur = buckets[idx];
        HashNode<K, V>* prev = nullptr;

        while (cur != nullptr) {
            if (cur->key == key) {
                if (prev == nullptr)
                    buckets[idx] = cur->next;
                else
                    prev->next = cur->next;
                delete cur;
                itemCount--;
                return true;
            }
            prev = cur;
            cur = cur->next;
        }
        return false;
    }

    void clear() {
        if (buckets == nullptr) return;
        for (size_t i = 0; i < bucketCount; i++) {
            HashNode<K, V>* cur = buckets[i];
            while (cur != nullptr) {
                HashNode<K, V>* nextNode = cur->next;
                delete cur;
                cur = nextNode;
            }
            buckets[i] = nullptr;
        }
        itemCount = 0;
    }

    size_t size() const {
        return itemCount;
    }

    bool empty() const {
        return itemCount == 0;
    }

    size_t getBucketCount() const {
        return bucketCount;
    }
};

#endif