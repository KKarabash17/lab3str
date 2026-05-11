#include "WorkerDb.hpp"
#include <iostream>
WorkerDb::WorkerDb(){
     capacity=10;
    entries=new Entry[capacity];
    size=0;
}
WorkerDb::~WorkerDb(){
    delete [] entries;
}
static int hashKey(const char* key, int cap) {
    unsigned h = 0;
    for (int i = 0; key[i]; i++)
        h = h * 31 + (unsigned char)key[i];
    return (int)(h % (unsigned)cap);
}
WorkerData& WorkerDb::operator[](const char* key){
    // TODO: проанализируйте в терминах big-O части вашей реализации: поиск и перевыделение памяти
    // для перевыделения проанализируйте сложность одного вызова оператора [] в лучшем и худшем случае
    // подсчитайте, сколько раз операций по выделению памяти будет нужно для N последовательных вставок (например, 1000)
    // TODO: как можно сделать быстрее эту операцию? какие структуры данных это позволяют сделать
    if (size * 10 >= capacity * 7) {
        int oldCap = capacity;
        Entry* oldEntries = entries;
        capacity *= 2;
        entries = new Entry[capacity];
        size = 0;
        for (int i = 0; i < oldCap; i++) {
            if (oldEntries[i].occupied) {
                int idx = hashKey(oldEntries[i].key.c_str(), capacity);
                while (entries[idx].occupied)
                    idx = (idx + 1) % capacity;
                entries[idx] = std::move(oldEntries[i]);
                entries[idx].occupied = true;
                size++;
            }
        }
        delete[] oldEntries;
    }

    int idx = hashKey(key, capacity);
    while (entries[idx].occupied && entries[idx].key != key)
        idx = (idx + 1) % capacity;

    // TODO: доказать, что элемента нет дальше по (закольцованному) массиву и вставка нового элемента правомерна
    if (!entries[idx].occupied) {
        entries[idx].key = key;
        entries[idx].value = WorkerData();
        entries[idx].occupied = true;
        size++;
    }
    return entries[idx].value;
}
Iterator WorkerDb::begin() {
    Entry* p = entries;
    Entry* e = entries + capacity;
    while (p != e && !p->occupied) ++p;
    return Iterator(p, e);
}

Iterator WorkerDb::end() {
    Entry* e = entries + capacity;
    return Iterator(e, e);
}

bool Iterator::operator!=(const Iterator& other){
    return ptr!=other.ptr;
 }
    bool Iterator::operator==(const Iterator& other){
        return ptr==other.ptr;
    }