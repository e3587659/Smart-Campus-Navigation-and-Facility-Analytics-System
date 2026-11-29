// Hash table for facility IDs
#include "FacilityHashTable.h"
#include "FileHelp.h"

// Makes 101 empty buckets
FacilityHashTable::FacilityHashTable(int cap)
    : capacity(cap > 0 ? cap : DEFAULT_CAPACITY), size(0), collisions(0) {
    buckets.resize(capacity);
}

// Turns an ID into a bucket number going from 0-100
int FacilityHashTable::hash(const std::string& normalizedKey) const {
    unsigned long h = 5381;
    for (char c : normalizedKey) {
        h = h * 33 + static_cast<unsigned char>(c);
    }
    return static_cast<int>(h % static_cast<unsigned long>(capacity));
}

// Adds an ID if valid and says no if it's a duplicate
bool FacilityHashTable::insert(const std::string& id, int index) {
    std::string key = toUpperStr(trim(id));
    std::list<Entry>& bucket = buckets[hash(key)];

    for (const Entry& e : bucket) {
        if (e.key == key) {
            return false;
        }
    }
// Bucket not empty = collision
if (!bucket.empty()) {
        collisions++;
    }

    bucket.push_back(Entry{key, index});
    size++;
    return true;
}

// Helps in finding an ID by checking only its bucket
int FacilityHashTable::find(const std::string& id) const {
    std::string key = toUpperStr(trim(id));
    const std::list<Entry>& bucket = buckets[hash(key)];
    for (const Entry& e : bucket) {
        if (e.key == key) {
            return e.index;
        }
    }
    return -1;
}
