#include "matrix.hpp"
#include <iostream>
 void Matrix::alloc_memory(){
        data=new double*[rows];
        for(int i=0;i<rows;++i){
            data[i]=new double[cols];
        }
    }
 void Matrix::dealloce_memory(){
        for(int i=0;i<rows;++i){
            delete[] data[i];
        }
        delete[] data;
    }
Matrix&Matrix::operator=(const Matrix&other){
    if(this==&other){
        return *this;
    }
   dealloce_memory();
    rows=other.rows;
    cols=other.cols;
    alloc_memory();
    for(int i=0;i<rows;++i){
        for(int j=0;j<cols;++j){
            data[i][j]=other.data[i][j];
        }
    }
    return *this;

}
Matrix::Matrix(int n){
    rows=n;
    cols=n;
    alloc_memory();
    for(int i=0;i<rows;++i){
        for(int j=0;j<cols;j++){
            if(i==j){
            data[i][j]=1.0;
            }
            else{
                data[i][j]=0.0;
            }
        }
    }
}
Matrix:: Matrix(int n, int m, double value){
   rows=n;
   cols=m;
    data=new double*[rows];
    for(int i=0;i<rows;++i){
        data[i]=new double[cols];
        for(int j=0;j<cols;++j)
        data[i][j]=value;
    }
    }

void Matrix::m_zero(){
    for(int i=0;i<rows;++i){
        for(int j=0;j<cols;++j){
            data[i][j]=0.0;
        }
    }
}
Matrix::~Matrix(){
    for(int i=0;i<rows;++i){
        delete [] data[i];
    }
    delete[] data;
}
double Matrix::get(int i, int j){
      return data[i][j];
    }
    void Matrix::set(int i, int j, double value){
        data[i][j]=value;
    }
    int Matrix::get_width(){
        return cols;
    }
    int Matrix::get_height(){
        return rows;
    }
    void Matrix::negate(){
        for(int i=0;i<rows;++i){
            for(int j=0;j<cols;++j){
              data[i][j]=-data[i][j];
            }
        }
    }
    void Matrix::add_in_place(Matrix &other){
        if(rows!= other.rows ||cols !=other.cols){
              throw std::invalid_argument("Incompatible matrix dimensions");
        }
       for(int i=0;i<rows;++i){
        for(int j=0;j<cols;++j){
            data[i][j]+=other.data[i][j];
        }
       }
    }
    Matrix::Matrix(const Matrix&other){
        rows=other.rows;
        cols=other.cols;
       alloc_memory();
       for(int i=0;i<rows;++i){
        for(int j=0;j<cols;++j){
            data[i][j]=other.data[i][j];
        }
       }
    }
    Matrix Matrix::multiply(Matrix &other){
        if(cols!=other.rows){
             throw std::invalid_argument("Размеры не совместимы для умножения");
        }
        Matrix result(rows, other.cols,0.0);
        for(int i=0;i<rows;++i){
            for(int j=0;j<other.cols;++j){
                for(int k=0;k<cols;++k){
                    result.data[i][j]+=data[i][k]*other.data[k][j];
                }
            }
        }
        return result;
    }


    //Операторы 
    Matrix&Matrix::operator+=(const Matrix& other){
    if(rows!=other.rows || cols!=other.cols ){
       throw std::invalid_argument("Размеры матрицы не совпадают");
        }
    for(int i=0;i<rows;++i){
        for(int j=0;j<cols;++j){
            data[i][j]+=other.data[i][j];
        }
    }
    return *this;
    }
    Matrix& Matrix:: operator-=(const Matrix& other){
        if(rows!=other.rows || cols!=other.cols){
            throw std::invalid_argument("Размеры не совпадают");
        }
        for(int i=0;i<rows;i++){
            for(int j=0; j<cols;j++){
                data[i][j]-=other.data[i][j];
            }
        }    
        return *this;
    }
    Matrix& Matrix::operator*=(double mult){
        for(int i=0;i<rows;i++){
            for(int j=0;j<cols;j++){
                data[i][j]*=mult;
            }
        }
        return *this;
    }
    Matrix& Matrix::operator/=(double scalar){
        for(int i=0;i<rows;i++){
            for(int j=0;j<cols;j++){
                data[i][j]/=scalar;
            }
        }
        return *this;
    }
    Matrix Matrix::operator+(const Matrix& other)const{
        if(rows!=other.rows || cols!=other.cols){
            throw std::invalid_argument("Размеры не совпадают");
        }
        Matrix result(*this);
        result+=other;
        return result;
    }
    Matrix Matrix::operator-(const Matrix& other)const{
        Matrix result(*this);
        result-=other;
        return result;
    }
    Matrix Matrix::operator*(const Matrix&other)const {
        Matrix result(*this);
        result.multiply(const_cast<Matrix&>(other));
        return result;
    }
    Matrix Matrix::operator*(double mult)const{
        Matrix result(*this);
        result*=mult;
        return result;
    }
    Matrix Matrix ::operator/(double scalar)const{
        Matrix result(*this);
        result/=scalar;
        return result;
    }
 Matrix operator*(double scalar, const Matrix& m){
    Matrix result(m);
    result*=scalar;
    return result;
 }
 Matrix operator-(const Matrix&m){
    Matrix result(m);
    result.negate();
    return result;
 }