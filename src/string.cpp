#include <iostream>
using namespace std;
#include "string.hpp"
Mystring:: Mystring(){
    length=0;
    data=new char[1];
    data[0]='\0';
}
   Mystring::Mystring(const char* str ){
     length=strlen(str);
     data=new char[length+1];
     strcpy(data,str);
   }
   Mystring::Mystring(const Mystring& other){
      length=other.length;
      data=new char[length+1];
    strcpy(data, other.data);
   }
    Mystring& Mystring:: operator=(const Mystring& other){
        if(this==&other) return *this;
        delete[] data;
        length=other.length;
        data= new char[strlen(other.data)+1];
        strcpy(data, other.data);
      return *this;
   }
   Mystring::~Mystring(){
    delete [] data;
   }
    char Mystring::get(int i){
        if(i<0 || i>=length){
            throw std::invalid_argument(" Ошибка");
        }
        return data[i];
    }
    void Mystring::set(int i, char c){
         data[i]=c;
    }
    void Mystring::set_new_string(const char *str){
        delete [] data;
        length=strlen(str);
        data=new char[length+1];
        strcpy(data,str); 
        }
    void Mystring::print(){
        cout<<data<<endl;
    }
    void Mystring::read_line(){
        delete[] data;
        char buffer[1000];
        cin.getline(buffer,1000);
        length=strlen(buffer);
        data=new char[length+1];
        strcpy(data,buffer);
    }
    Mystring& Mystring::operator+=(const Mystring&other){
      if(!data&&!other.data){
        return *this;
      }
      size_t newlength=length+other.length;
      char *string=new char[newlength+1];
      strcpy(string, data);
      strcat(string,other.data);
      delete [] data;
      data=string;
      length=newlength;
      return *this;
    }
    Mystring Mystring::operator+(const Mystring&other)const{
      Mystring result(*this);
      result+=other;
      return result;
    }
    Mystring &Mystring::operator+=(const char*str){
      Mystring tmp(str);
      return *this+=tmp;
    }
    Mystring Mystring::operator+(const char* str)const{
      Mystring result(*this);
      result+=str;
      return result;
    }
    Mystring operator+(const char*str, const Mystring&s){
        Mystring result(str);
      result+=s;
      return result;
    }
    Mystring::Mystring(Mystring&&other){
        data=other.data;
        length=other.length;
        other.data=nullptr;
        other.length=0;
    }
    Mystring& Mystring::operator=(Mystring&&other){
    if(this== &other) return*this;
    delete[] data;
    data=other.data;
    length=other.length;
    other.data=nullptr;
    other.length=0;
    return *this;
    }
    bool Mystring::operator==(const Mystring& other)const {
    if (!data && !other.data) return true;
    if (!data || !other.data) return false;
    return strcmp(data, other.data) == 0; 
}
bool Mystring::operator!=(const Mystring& other)const{
return !(*this==other);
}
bool Mystring::operator<(const Mystring&other)const{
    if(!data && !other.data) return false;
    if(!data) return true;
    if(!other.data) return false;
    return strcmp(data,other.data)<0;
}
bool Mystring::operator<=(const Mystring& other)const{
    return (*this<other || *this==other);
}
bool Mystring::operator==(const char* str)const{
  if(!data && !str) return true;
  if(!data || !str) return false;
  return strcmp(data,str)==0;
}
bool Mystring::operator!=(const char *str){
    return !(*this==str);
}
bool Mystring:: operator<(const char* str)const{
    if(!data && !str) return false;
     if(!data )return true;
     if(!str) return false;
     return strcmp(data, str)<0;
}
bool Mystring::operator<=(const char*str)const{
    return (*this <str ||* this==str);
}
bool operator==(const char*str,const Mystring& s){
return  s==str;
}
bool operator<=(const char*str, const Mystring&s){
return (str<s || str==s);
}
bool operator!=(const char*str, const Mystring&s){
    return !(str==s);
}
bool operator<(const char* str, const Mystring&s){
    return !(s<=str);
}
const char* Mystring::c_str() const { return data; }
char& Mystring::operator[](int i){
    if(!data) throw std::runtime_error("пустая строка");
    if(i<0 || i>length) throw std::out_of_range("выход за пределы массива");
    return data[i];
}
ostream& operator<<(ostream& os, const Mystring&s){
    os<<s.data;
    return os;
}
istream& operator>>(istream& is, Mystring&s){
    char buffer[1000];
    is.getline(buffer,1000);
    delete[] s.data;
    s.length=strlen(buffer);
    s.data=new char[s.length+1];
    strcpy(s.data,buffer);
    return is;

}