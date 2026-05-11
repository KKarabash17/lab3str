#pragma once
#include<cstdio>
#include <cstring>
class IFILE{
  public:
  virtual ~IFILE()=default;
  virtual bool can_read()const = 0;
  virtual bool can_write()const =0;
  virtual size_t read(void*buf, size_t max_bytes)=0;
  virtual size_t write(const void*buf, size_t n_bytes)=0;
};
class Basefile: public IFILE{
    protected:
    FILE* file;
    bool owns_file;
    public:
    virtual~Basefile();
    Basefile();
    Basefile(const char* path, const char* mode );
    Basefile(FILE*f);
    Basefile(const Basefile&)=delete;
    Basefile& operator=(const Basefile&)=delete;
   Basefile(Basefile&& other);
   Basefile& operator=(Basefile&& other);

    bool is_open() const;
    bool can_read() const override;
    bool can_write() const override;

    size_t write_raw(const void* buf, size_t n_bytes);
    size_t read_raw( void* buf,size_t max_bytes);

    long tell();
    bool seek(long offset);

   virtual size_t read(void*buf, size_t max_bytes) override;
   virtual size_t write(const void*buf, size_t n_bytes)override;
};
class Base32File: public Basefile {
    char map[32];
    int encoded32_size(int raw_size);
    int decoded32_size(int encode_size);

    size_t encode32(const char *raw_data, int raw_size, char *dst);
    size_t decode32(const char *encoded_data, int encoded_size, char *dst);

    char write_buf[5];
    int  write_buf_size;

    char read_buf[5];
    int  read_buf_size;
    int  read_buf_pos;

    public:

    Base32File(const char*path, const char*mode, const char* table="ABCDEFGHIJKLMNOPQRSTUVWXYZ234567");
    Base32File(FILE*f,const char*table="ABCDEFGHIJKLMNOPQRSTUVWXYZ234567");
    ~Base32File();

    void flush();
    size_t write(const void* buf, size_t n_bytes)override;
    size_t read(void* buf, size_t max_bytes)override;
};
class Rlefile: public Basefile { 
 char* compressed_buffer; 
  size_t buffer_size;
  size_t buffer_pos;       // TODO: узнать про паттерн декоратор
  size_t buffer_capacity;

  size_t compress_rle(const char* raw_data, size_t raw_size, char* dst);
  size_t decompress_rle(const char* compressed_data, size_t compressed_size, char* dst);

  public:
 ~Rlefile();
  Rlefile(const char* path, const char* mode);
  Rlefile(FILE*f);
  size_t write(const void*buf,size_t n_bytes)override;
  size_t read(void* buf, size_t max_bytes)override;
};

class Base32File2: public IFILE {
  IFILE* file;
  char map[32];
  int encoded32_size(int raw_size);
  int decoded32_size(int encoded_size);
  size_t encode32(const char *raw_data, int raw_size, char *dst);
  size_t decode32(const char *encoded_data, int encoded_size, char *dst,size_t max_bytes);

public:
  Base32File2(IFILE* file, const char* table="ABCDEFGHIJKLMNOPQRSTUVWXYZ234567");
  virtual ~Base32File2();
  size_t write(const void* buf, size_t n_bytes)override;
  size_t read(void* buf, size_t max_bytes)override;
  bool can_read() const override;
  bool can_write() const override;
};

class RleFile2: public IFILE{
  IFILE *file;
 char* compressed_buffer;
 size_t buffer_size;
 size_t buffer_pos;
 size_t buffer_capacity;
 size_t compress_rle(const char* raw_data, size_t raw_size, char* dst);
 size_t decompress_rle(const char* compressed_data, size_t compressed_size, char* dst);

  public:
  virtual ~RleFile2();
 RleFile2(IFILE* f) : file(f), compressed_buffer(nullptr), buffer_size(0), buffer_pos(0), buffer_capacity(0) {}
  size_t write(const void*buf,size_t n_bytes)override;
  size_t read(void* buf, size_t max_bytes)override;
 bool can_read() const override;
  bool can_write() const override;
};
