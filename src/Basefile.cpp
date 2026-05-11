#include "Basefile.hpp"
#include <cstdio>
#include <cstring>
#include <iostream>
using namespace std;
#ifdef DEBUG
#define DEBUG_OUT(...) std::cout<<__VA_ARGS__<<std::endl;
#else
#define DEBUG_OUT(...)
#endif
     Basefile::~Basefile(){
        if(owns_file&& file){
            fclose(file);
        }
        DEBUG_OUT("Деструктор базового класса");
     }
     Basefile::Basefile(): file(nullptr), owns_file(false){
        DEBUG_OUT("Конструктор базового класса Basefile");
     }
     Basefile::Basefile(const char*path, const char*mode ): owns_file(true){
        DEBUG_OUT("Конструктор базового класса.");
     file=fopen(path,mode);
     }
      Basefile::Basefile(FILE*f):owns_file(false),file(f){
        DEBUG_OUT("КОнструткор базового класса.");
      }
      Basefile::Basefile(Basefile&& other){
        file=other.file;
        owns_file=other.owns_file;
        other.file=nullptr;
        other.owns_file=false;
      }
      Basefile& Basefile::operator=(Basefile&& other){
        if(this!=&other){
            if(owns_file && file) fclose(file);
            file=other.file;
            owns_file=other.owns_file;
            other.file=nullptr;
            other.owns_file=false;
        }
        return *this;
      }
    bool Basefile::is_open() const{
        return file!=nullptr;
    }
    bool Basefile::can_read() const{
       if(!is_open()) return false;
        return true;
    }
    bool Basefile::can_write() const{
       if(!is_open()) return false;
       return true;
    }
    size_t Basefile::write_raw(const void* buf, size_t n_bytes){
      if(!file)return 0;
        return fwrite(buf,1,n_bytes,file);
    }
    size_t Basefile::read_raw( void* buf,size_t max_bytes){
        if(!file) return 0;
         return fread(buf,1,max_bytes,file);
    }
    long Basefile::tell(){
        if(!is_open())return -1;
        return ftell(file);
    }
    bool Basefile::seek(long offset){
        if(!is_open())return false;
        return fseek(file,offset,SEEK_SET)==0;
    }
    size_t Basefile::read(void*buf, size_t max_bytes){
        if(!file) return 0;
        return read_raw(buf, max_bytes);
    }
    size_t Basefile::write(const void*buf, size_t n_bytes){
     if(!file) return 0;
     return write_raw(buf,n_bytes);
    }
    //Base32File
    Base32File::~Base32File(){
        DEBUG_OUT("деструктор производного класса base32.");
    }


Base32File::Base32File(FILE* f, const char* table)
    : Basefile(f), write_buf_size(0), read_buf_size(0), read_buf_pos(0)
    {
        DEBUG_OUT("Конструктор производного класса.");
    strncpy(map, table, 32);
    };
/*
    size_t Base32File::read(void*buf , size_t max_bytes){
        if(!file || !buf ||max_bytes==0) return 0;
         if (!is_open()) return 0;
    size_t encoded_max = (max_bytes * 8 + 4) / 5; //проверить
    char* encoded = new char[encoded_max + 1];
    size_t bytes_read = read_raw(encoded, encoded_max);
    size_t decoded = decode32(encoded, bytes_read, static_cast<char*>(buf));
    delete[] encoded;
    return decoded;
    }
    int Base32File::encoded32_size(int raw_size){
    if (raw_size <= 0) return 0;
    return ((raw_size * 8) + 4) / 5; 
    }
      int Base32File::decoded32_size(int encode_size){
     if (encode_size <= 0) return 0;
    return (encode_size * 5) / 8;  
      }
    */
   size_t Base32File::read(void* buf, size_t max_bytes){
    if (!is_open() || !buf || max_bytes == 0) return 0;
    char* out = static_cast<char*>(buf);
    size_t total = 0;
    while (total < max_bytes) {
        if (read_buf_pos < read_buf_size) {
            out[total++] = read_buf[read_buf_pos++];
            continue;
        }
        char encoded[8];
        size_t got = read_raw(encoded, 8);
        if (got == 0) break;
        char decoded[5];
        size_t dec = decode32(encoded, (int)got, decoded);
        if (dec == 0) break;

        read_buf_size = (int)dec;
        read_buf_pos  = 0;
        for (int k = 0; k < (int)dec; k++) read_buf[k] = decoded[k];
    }
    return total;
}
    size_t Base32File::encode32(const char *raw_data, int raw_size, char *dst){
     if (!raw_data || raw_size <= 0 || !dst) return 0;

    int dataLength = raw_size * 8;
    int paddedLength = dataLength + (5 - (dataLength % 5)) % 5;//проверить (выглядит корректно)
    int* binaryData = new int[paddedLength];
    int counter = 0;

    for (int i = 0; i < raw_size; i++) {
        char c = raw_data[i];
        for (int j = 7; j >= 0; j--) {
            binaryData[counter++] = (c >> j) & 1;
        }
    }
    for (int i = dataLength; i < paddedLength; i++) {
        binaryData[i] = 0;
    }

    // TODO: проверить следующие варианты: 
    // 1. Буфер из 6 байт записать сразу, а считать буферами по 2 байта
    // 2. Буфер из 6 байт записать по 2 байта, а считать сразу
    // Убедиться, что это работает

    int resultSize = paddedLength / 5;
    int* encodedValues = new int[resultSize];
    for (int i = 0; i < paddedLength; i += 5) {
        int currentValue = 0;
        for (int j = 0; j < 5; j++) {
            currentValue = (currentValue << 1) | binaryData[i + j];
        }
        encodedValues[i / 5] = currentValue;
    }
    for (int i = 0; i < resultSize; i++) {
        if (encodedValues[i] >= 0 && encodedValues[i] < 32) {
            dst[i] = map[encodedValues[i]];
        } else {
            dst[i] = '?';
        }
    }

    delete[] binaryData;
    delete[] encodedValues;
    return resultSize;
}
void Base32File::flush(){
    if (write_buf_size > 0 && is_open()) {
        char encoded[8];
        size_t enc = encode32(write_buf, write_buf_size, encoded);
        write_raw(encoded, enc);
        write_buf_size = 0;
    }
}

size_t Base32File::decode32(const char *encoded_data, int encoded_size, char *dst){
     if (!encoded_data || !dst || encoded_size <= 0) return 0;
    
    int totalBits = encoded_size * 5;
    int* binaryData = new int[totalBits];
    int bitIndex = 0;

    for (int i = 0; i < encoded_size; i++) {
        char symbol = encoded_data[i];
        int val = -1;
        for (int j = 0; j < 32; j++) {
            if (map[j] == symbol) {
                val = j;
                break;
            }
        }
        if (val == -1) {
            delete[] binaryData;
            return 0; 
        }
        for (int j = 4; j >= 0; j--) {
            binaryData[bitIndex++] = (val >> j) & 1;
        }
    }

    int byteIndex = 0;
    int maxBytes = (encoded_size * 5) / 8;//
    for (int i = 0; i < totalBits&& byteIndex < maxBytes; i += 8) {
        int byte = 0;
        for (int j = 0; j < 8 && i + j < totalBits; j++) {
            byte = (byte << 1) | binaryData[i + j];
        }
        dst[byteIndex++] = static_cast<char>(byte);
    }

    delete[] binaryData;
    return byteIndex;
}
   size_t Base32File::write(const void* buf, size_t n_bytes){
    if (!is_open() || !buf || n_bytes == 0) return 0;
    const char* data = static_cast<const char*>(buf);
    size_t i = 0;
    while (i < n_bytes && write_buf_size < 5) {
        write_buf[write_buf_size++] = data[i++];
    }
    if (write_buf_size == 5) {
        char encoded[8];
        encode32(write_buf, 5, encoded); 
        write_raw(encoded, 8);
        write_buf_size = 0;
    }
    while (i + 5 <= n_bytes) {
        char encoded[8];
        encode32(data + i, 5, encoded);
        write_raw(encoded, 8);
        i += 5;
    }
    while (i < n_bytes) {
        write_buf[write_buf_size++] = data[i++];
    }

    return n_bytes;
}
Base32File::Base32File(const char* path, const char* mode, const char* custom_table)
:Basefile(path,mode), write_buf_size(0), read_buf_size (0), read_buf_pos(0)
{
    DEBUG_OUT("Конструктор производного класса.");
    strncpy(map, custom_table, 32);
}
//RleFile
Rlefile::~Rlefile(){
    DEBUG_OUT("деструткор производного класса Rlefile.");
    delete [] compressed_buffer;
}
    
Rlefile::Rlefile(const char* path, const char*mode):  Basefile(path,mode) {
    compressed_buffer = nullptr;
    buffer_size = 0;
    buffer_pos = 0;
    buffer_capacity = 0;
    DEBUG_OUT("КОнструктор производного класса Rlefile.");
}
Rlefile::Rlefile(FILE*f): Basefile(f){
     compressed_buffer = nullptr;
        buffer_size = 0;
        buffer_pos = 0;
        buffer_capacity = 0;
    DEBUG_OUT("КОнструктор производного класса Rlefile.");
}

size_t Rlefile::compress_rle(const char* raw_data, size_t raw_size, char* dst){
    if (!raw_data || raw_size == 0 || !dst) return 0;
    size_t dst_pos = 0;
    char current = raw_data[0];
    unsigned char count = 1; 
    for(int i=1; i<raw_size; i++){
        if(current==raw_data[i] && count < 255) {
            count++;
        }
    else{
        dst[dst_pos]=count;
        dst[dst_pos + 1]= current;
        dst_pos += 2;
        current = raw_data[i];
        count=1;
    }
}
    dst[dst_pos]=count;
    dst[dst_pos +1]=current;
    dst_pos+=2;
return dst_pos;
}

size_t Rlefile::decompress_rle(const char* compressed_data, size_t compressed_size, char* dst){
    if (!compressed_data || compressed_size == 0 || !dst) return 0;
    if (compressed_size % 2 != 0){
        cout<<"некорректно сжатые данные"<<endl;
        return 0;
    }
    size_t dst_pos=0;
    unsigned char count=0;
    for(int i=0; i<compressed_size; i+=2){
        count= static_cast<unsigned char>(compressed_data[i]); 
        for(unsigned char  j=0; j<count;j++){
            dst[dst_pos + j]=compressed_data[i+1];
        }
        dst_pos += count;
    }
return dst_pos;
}
size_t Rlefile::write(const void* buf, size_t n_bytes) {
    if(!file || !buf || n_bytes == 0) return 0;
    
     if (!is_open()) return 0;

    const char* raw_data = static_cast<const char*>(buf);
    char* compressed = new char[2 * n_bytes];
    
    size_t compressed_size = compress_rle(raw_data, n_bytes, compressed);
    size_t bytes_written = write_raw(compressed, compressed_size);
    
    delete[] compressed;
    
    return bytes_written;
}

size_t Rlefile::read(void* buf, size_t max_bytes) {
    if(!file || !buf || max_bytes == 0) return 0;
    
    char* output = static_cast<char*>(buf);

    if (buffer_pos >= buffer_size) {
        const size_t chunk_size = 1024;
        if (buffer_capacity < chunk_size) {
            if (compressed_buffer != nullptr) delete[] compressed_buffer;
            compressed_buffer = new char[chunk_size];
            buffer_capacity = chunk_size;
        }
        size_t bytes_read = read_raw(compressed_buffer, chunk_size);
        if (bytes_read == 0 || bytes_read % 2 != 0) {
            buffer_size = 0;
            buffer_pos = 0;
            return 0;
        }
        buffer_size = bytes_read;
        buffer_pos = 0;
    }

    size_t decompressed_size = 0;
    size_t pos = buffer_pos;
    char* out_ptr = output;

    while (pos < buffer_size && decompressed_size < max_bytes) {
        unsigned char count = static_cast<unsigned char>(compressed_buffer[pos]);
        char value = compressed_buffer[pos + 1];
        if (decompressed_size + count <= max_bytes) {
            for (size_t j = 0; j < count; j++) {
                *out_ptr++ = value;
            }
            decompressed_size += count;
            pos += 2;
        } else {
            break; 
        }
    }
    buffer_pos = pos;

    return decompressed_size;
}

//Base32File2
 Base32File2::Base32File2(IFILE*file, const char* table): file(file){
  strncpy(map,table, 32);
  DEBUG_OUT("Конструктор производного класса Base32File2");
 }
Base32File2::~Base32File2(){
    delete file;
}
 size_t Base32File2::encode32(const char* raw_data, int raw_size, char* dst){
    if (!raw_data || !dst || raw_size <= 0) return -1;
    int dataLength = raw_size * 8;
    int paddedLength = dataLength + (5 - (dataLength % 5)) % 5;
    int* binaryData = new int[paddedLength];
    int counter = 0;

    for (int i = 0; i < raw_size; i++) {
        char c = raw_data[i];
        for (int j = 7; j >= 0; j--) {
            binaryData[counter++] = (c >> j) & 1;
        }
    }
    for (int i = dataLength; i < paddedLength; i++) {
        binaryData[i] = 0;
    }

    int resultSize = paddedLength / 5;
    int* encodedValues = new int[resultSize];
    for (int i = 0; i < paddedLength; i += 5) {
        int currentValue = 0;
        for (int j = 0; j < 5; j++) {
            currentValue = (currentValue << 1) | binaryData[i + j];
        }
        encodedValues[i / 5] = currentValue;
    }

    for (int i = 0; i < resultSize; i++) {
        if (encodedValues[i] >= 0 && encodedValues[i] < 32) {
            dst[i] = map[encodedValues[i]];
        } else {
            dst[i] = '?';
        }
    }
    delete[] binaryData;
    delete[] encodedValues;
    return resultSize;
}

size_t Base32File2::decode32(const char* encoded_data, int  encoded_size, char*dst,size_t max_bytes){
    if (!encoded_data || !dst || encoded_size <= 0) return 0;
    
     int totalBits = encoded_size * 5;
    int* binaryData = new int[totalBits];
    int bitIndex = 0;
    for (int i = 0; i < encoded_size; i++) {
        char symbol = encoded_data[i];
        int val = -1;
        for (int j = 0; j < 32; j++) {
            if (map[j] == symbol) {
                val = j;
                break;
            }
        }
        if (val == -1) {
            delete[] binaryData;
            return 0;
        }
        for (int j = 4; j >= 0; j--) {
            binaryData[bitIndex++] = (val >> j) & 1;
        }
    }
    size_t byteIndex = 0;
    for (int i = 0; i < totalBits && byteIndex < max_bytes; i += 8) {
        int byte = 0; 
        for (int j = 0; j < 8 && i + j < totalBits; j++) {
            byte = (byte << 1) | binaryData[i + j];
        }
        dst[byteIndex++] = static_cast<char>(byte);
    }
    delete[] binaryData;
    return byteIndex;
}

size_t Base32File2::write(const void* buf, size_t n_bytes){
    char* raw_data = static_cast<char*>(const_cast<void*>(buf));
    size_t encoded_size = (n_bytes * 8 + 4) / 5;
    char* encoded = new char[encoded_size];
    size_t written = encode32(raw_data, n_bytes, encoded);
    size_t bytes_written = file->write(encoded, written);
    delete[] encoded;
    return bytes_written;
}
size_t Base32File2::read(void*buf, size_t max_bytes){
if(!file || !buf ||max_bytes==0) return 0;
        size_t encoded_size= encoded32_size(max_bytes);
        char* encoded_buf=new char[encoded_size+1];
        size_t read_bytes =file->read(encoded_buf, encoded_size);
    if(read_bytes == 0) {
        delete[] encoded_buf;
        return 0;
    }
         size_t decoded_result=decode32(encoded_buf, read_bytes,static_cast<char*>(buf),max_bytes);
         delete [] encoded_buf;
         return (decoded_result>0)? decoded_result : 0;
}
  int Base32File2::encoded32_size(int raw_size){
    if (raw_size <= 0) return 0;
    return ((raw_size * 8) + 4) / 5; 
  }
  int Base32File2::decoded32_size(int encoded_size){
    if(encoded_size<=0) return 0;
    return ((encoded_size*5)+4)/8;
  }
 bool Base32File2::can_read() const {
    return file ? file->can_read(): false;
 }

bool Base32File2::can_write() const {
    return file ? file->can_write(): false;
 }

 //RleFile2
 RleFile2::~RleFile2(){
    delete [] compressed_buffer;
    delete file;
 } 
 size_t RleFile2::compress_rle(const char* raw_data, size_t raw_size, char* dst){
    if (!raw_data || raw_size == 0 || !dst) return 0;
    size_t dst_pos = 0;
    char current = raw_data[0];
    unsigned char count = 1; 
    for(int i=1; i<raw_size; i++){
        if(current==raw_data[i] && count < 255) {
            count++;
        }
    else{
        dst[dst_pos]=count;
        dst[dst_pos + 1]= current;
        dst_pos += 2;
        current = raw_data[i];
        count=1;
    }
}
    dst[dst_pos]=count;
    dst[dst_pos +1]=current;
    dst_pos+=2;
return dst_pos;
}
size_t RleFile2::decompress_rle(const char* compressed_data, size_t compressed_size, char* dst){
    if (!compressed_data || compressed_size == 0 || !dst) return 0;
    if (compressed_size % 2 != 0){
        std::cout<<"malformed compressed data"<<std::endl;
        return 0;
    }
    size_t dst_pos=0;
    unsigned char count=0;
    for(int i=0; i<compressed_size; i+=2){
        count= static_cast<unsigned char>(compressed_data[i]); 
        for(unsigned char  j=0; j<count;j++){
            dst[dst_pos + j]=compressed_data[i+1];
        }
        dst_pos += count;
    }
return dst_pos;
}
size_t RleFile2::write(const void*buf,size_t n_bytes){
   if(!file || !buf || n_bytes ==0) return 0;
   const char* raw_data = static_cast<const char*>(buf);
    char* compressed = new char[2 * n_bytes];
    size_t compressed_size = compress_rle(raw_data, n_bytes, compressed);
    size_t bytes_written = file->write(compressed, compressed_size); 
    delete[] compressed;
    return bytes_written;
}

size_t RleFile2::read(void*buf, size_t max_bytes){
if (!can_read()) return 0;
    char* output = static_cast<char*>(buf);
    if (buffer_pos >= buffer_size) {
        const size_t chunk_size = 1020;
     if (buffer_capacity < chunk_size) {
            if (compressed_buffer != nullptr) delete[] compressed_buffer;
            compressed_buffer = new char[chunk_size];
            buffer_capacity = chunk_size;
        }
        size_t bytes_read = file->read(compressed_buffer, chunk_size);
        if (bytes_read == 0 || bytes_read % 2 != 0) {
            buffer_size = 0;
            buffer_pos = 0;
            return 0;
        }
        buffer_size = bytes_read;
        buffer_pos = 0;
    }

    size_t decompressed_size = 0;
    size_t pos = buffer_pos;
    char* out_ptr = output;

    while (pos < buffer_size && decompressed_size < max_bytes) {
        unsigned char count = static_cast<unsigned char>(compressed_buffer[pos]);
        char value = compressed_buffer[pos + 1];
        if (decompressed_size + count <= max_bytes) {
            for (size_t j = 0; j < count; j++) {
                *out_ptr++ = value;
            }
            decompressed_size += count;
            pos += 2;
        } else {
            break; 
        }
    }
    buffer_pos = pos;

    return decompressed_size;
}
bool RleFile2::can_read() const {
    return file ? file->can_read(): false;
}
bool RleFile2::can_write() const {
    return file ? file->can_write() :false;
}
