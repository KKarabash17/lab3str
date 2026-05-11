#pragma once
#include "string.hpp"
class Iterator;
struct WorkerData{
    Mystring name;
    int age;
    double salary;
    WorkerData():age(0), salary(0.0){}
    WorkerData(const char*n ,int a,double salary_val=0.0):name(n), age(a),salary(salary_val){}
};
struct Entry{
    Mystring key;
    WorkerData value;
    bool occupied = false;
};
class WorkerDb{
Entry* entries;
int size;
int capacity;
public:
WorkerDb();
~WorkerDb();
WorkerData&  operator[](const char* key);
friend class Iterator;
Iterator begin();
Iterator end();
};
class Iterator{
    Entry* ptr;
    Entry* end_ptr;
    public:
    Iterator(Entry* p, Entry* e): ptr(p), end_ptr(e){}
    WorkerData& operator*(){return ptr->value;}
    WorkerData* operator->(){return &ptr->value;}
    Mystring key(){return ptr->key;};
    Iterator& operator++(){
        ++ptr;
        while(ptr != end_ptr && !ptr->occupied) ++ptr;
        return *this;
    }
    bool operator!=(const Iterator& other);
    bool operator==(const Iterator& other);
};