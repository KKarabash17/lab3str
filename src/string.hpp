#pragma once
#include <iostream>
using namespace std;
class Mystring{
    char*data;
    int length;
    public:
    Mystring();
    Mystring(const char* str );
    char get(int i);
    void set(int i, char c);
    void set_new_string(const char *str);
    Mystring(const Mystring& other);
    void read_line();
    void print();
    ~Mystring();
    Mystring& operator=(const Mystring& other);
    Mystring operator+(const Mystring&other)const;
    Mystring& operator+=(const Mystring&other);
    Mystring &operator+=(const char*str);
    Mystring operator+(const char*str)const;
    friend Mystring operator+(const char*str, const Mystring&s);
    Mystring(Mystring&&other);
    Mystring& operator=(Mystring&&other);
    bool  operator==(const Mystring &other)const;
    bool operator!=(const Mystring& other)const;
    bool operator<(const Mystring&other)const;
    bool operator<=(const Mystring& other)const;
    bool operator==(const char*str)const;
    bool operator!=(const char*str);
    bool operator<(const char*str)const;
    bool operator<=(const char* str)const;
    friend bool operator==(const char*str, const Mystring&s);
    friend bool operator<(const char* str, const Mystring&s);
    friend bool operator<=(const char*str, const Mystring&s);
    char& operator[](int i);
    const char* c_str() const;
    friend ostream& operator<<(ostream& os, const Mystring&s);
    friend istream& operator>>(istream& is,  Mystring&s);
};
Mystring operator+(const char*str, const Mystring&s);
bool operator==(const char*str, const Mystring&s);
bool operator<(const char* str, const Mystring&s);
bool operator<=(const char*str, const Mystring&s);
bool operator!=(const char*str, const Mystring&s);
ostream& operator<<(ostream& os, const Mystring&s);
istream& operator>>(istream& is,  Mystring&s);