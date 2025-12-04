#include <iostream>
#include <list>
#include <vector>
#include <optional>
#include <string>
#include <functional>
#include "utils.cpp"

// Define the HashMap with Open Addressing and Linear Probing
template<typename K, typename V>
class OpenAddressingHashMap {
private:
    struct Entry {
        K key;
        V value;
        bool isOccupied;
        bool isDeleted;

        Entry() : isOccupied(false), isDeleted(false) {}
    };

    std::vector<Entry> table;
    int capacity;
    int size;

    int hash(const K& key) const {
        return hashCPF(key) % capacity;
    }

public:
    OpenAddressingHashMap(int cap = 8) : capacity(cap), size(0) {
        table.resize(capacity);
    }

    void insert(const K& key, const V& value) {
        if (size >= capacity / 2) resize();

        int idx = hash(key);
        while (table[idx].isOccupied && !table[idx].isDeleted && table[idx].key != key) {
            idx = (idx + 1) % capacity; // Linear probing
        }

        if (!table[idx].isOccupied || table[idx].isDeleted) {
            table[idx].key = key;
            table[idx].value = value;
            table[idx].isOccupied = true;
            table[idx].isDeleted = false;
            ++size;
        } else {
            table[idx].value = value; // Update existing value
        }
    }

    std::optional<V> get(const K& key) const {
        int idx = hash(key);
        while (table[idx].isOccupied) {
            if (!table[idx].isDeleted && table[idx].key == key) {
                return table[idx].value;
            }
            idx = (idx + 1) % capacity; // Linear probing
        }
        return std::nullopt;
    }

    void remove(const K& key) {
        int idx = hash(key);
        while (table[idx].isOccupied) {
            if (!table[idx].isDeleted && table[idx].key == key) {
                table[idx].isDeleted = true;
                --size;
                return;
            }
            idx = (idx + 1) % capacity; // Linear probing
        }
    }

private:
    void resize() {
        int newCapacity = capacity * 2;
        std::vector<Entry> newTable(newCapacity);

        for (const auto& entry : table) {
            if (entry.isOccupied && !entry.isDeleted) {
                int idx = std::hash<K>{}(entry.key) % newCapacity;
                while (newTable[idx].isOccupied) {
                    idx = (idx + 1) % newCapacity;
                }
                newTable[idx] = entry;
            }
        }

        table = std::move(newTable);
        capacity = newCapacity;
    }
};

// Define the HashMap with Separate Chaining
template<typename K, typename V>
class SeparateChainingHashMap {
private:
    struct Entry
    {
        K key;
        V value;
        Entry(const K &k, const V &v) : key(k), value(v) {}
    };

    std::vector<std::list<Entry>> table;
    int capacity;
    int size;

    int hash(const K &key) const
    {
        return hashCPF(key) % capacity;
        //return std::hash<K>{}(key) % capacity;
    }


public:
    SeparateChainingHashMap(int cap = 8) : capacity(cap), size(0)
    {
        table.resize(capacity);
    }

    void insert(const K &key, const V &value)
    {
        if (size >= capacity / 2) resize();
        int idx = hash(key);
        for (auto &entry : table[idx])
        {
            if (entry.key == key)
            {
                entry.value = value; // Atualiza o valor se a chave existir
                return;
            }
        }
        table[idx].emplace_back(key, value);
        ++size;
    }

    std::optional<V> get(const K &key) const
    {
        int idx = hash(key);
        for (const auto &entry : table[idx])
        {
            if (entry.key == key)
                return entry.value;
        }
        return std::nullopt;
    }

    void remove(const K &key)
    {
        int idx = hash(key);
        for (auto it = table[idx].begin(); it != table[idx].end(); ++it)
        {
            if (it->key == key)
            {
                table
                    [idx]
                        .erase(it);
                --size;
                return;
            }
        }
    }
private:
    void resize() {
        int newCapacity = capacity * 2;
        std::vector<std::list<Entry>> newTable(newCapacity);

        for (const auto& bucket : table) {
            for (const auto& entry : bucket) {
                int idx = std::hash<K>{}(entry.key) % newCapacity;
                newTable[idx].push_back(entry);
            }
        }

        table = std::move(newTable);
        capacity = newCapacity;
    }
};
