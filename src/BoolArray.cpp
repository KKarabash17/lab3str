#include "BoolArray.hpp"
#include <iostream>
#include <stdexcept>
BoolArray::Bit::operator bool()const{
return(byte>>bit)&1;
}
 BoolArray::Bit& BoolArray::Bit::operator=(bool val){
    if(val) byte|=(1<<bit);
    else byte&=~(1<<bit);
    return *this;
 }
 BoolArray::Bit& BoolArray::Bit::operator=(const Bit& other){
return *this=(bool) other;
 }
 BoolArray::BoolArray(const BoolArray& other): n(other.n){
    data=new unsigned char[byte_count()];
    for(int i=0;i<byte_count();++i){
        data[i]=other.data[i];
    }

 }
    BoolArray& BoolArray:: operator=(const BoolArray& other){
    if(this==&other) return *this;
    delete[] data;
    n=other.n;
    data=new unsigned char[byte_count()];
    for(int i=0;i<byte_count();++i)
        data[i]=other.data[i];
    return *this;
    }
    BoolArray::~BoolArray(){
        delete[] data;
    }
    int BoolArray::size() const{
        return n;
    }
  BoolArray::Bit BoolArray::operator[](int i){
    if(i<0 || i>=n ) throw std::out_of_range("Индекс некорректный");
   return Bit(data[i/8],i%8);
  }
  bool BoolArray::operator[](int i)const {
      if(i<0 || i>=n ) throw std::out_of_range("Индекс некорректный");
   return Bit(data[i/8],i%8);
  }
  void BoolArray::resize(int new_n, bool val){
    int new_bytes=(new_n+7)/8;
    unsigned char* new_data=new unsigned char[new_bytes]();
    int copy_bytes=byte_count()<new_bytes ?byte_count() :new_bytes;
    for(int i=0;i<copy_bytes;++i)
    new_data[i]=data[i];
    delete[] data;
    data=new_data;
    if(new_n >n&&val)
    for(int i=n;i<new_n;++i)
    data[i/8] |=(1<<(i%8));
    n=new_n;
  }