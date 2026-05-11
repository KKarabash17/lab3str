#pragma once
class BoolArray{
    unsigned char* data;
    int n;
    int byte_count() const{
        return (n+7)/8;
    }
    public:
    class Bit{
        unsigned char& byte;
        int bit;
        public:
        Bit(unsigned char&b, int bit): byte(b), bit(bit){}
       operator bool() const;
       Bit& operator=(bool val);
       Bit& operator=(const Bit& other);
    };
    Bit operator[](int i);
    BoolArray(int n, bool val=false): n(n){
        data =new unsigned char[byte_count()]();
        if(val)
        for(int i=0;i<n;++i){
            (*this)[i]=true;
        }
    }
    BoolArray(const BoolArray& other);
    BoolArray& operator=(const BoolArray& other);
    ~BoolArray();
    int size() const;
  bool operator[](int i)const ;
  void resize(int new_n, bool val=false);
};

