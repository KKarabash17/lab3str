#include <iostream>
#include "test.hpp"
using namespace std;
int main(){
animal a(5);
animal b(6);
int result=a+b;

//MyString addTxtExtension(const MyString &path) { return path + ".txt"; }//функция принимает
//путь как const Mystring& и возвращает новую строку с добавленным расширением .txt. 
//для этого вызывается оператор + с конкатенацией строки с литералом .txt 
//path передается как const значит operator+ должен быть константным иначе компилятр не разрешит 
//вызывать его на константеом объекте и не соберется функция результат строка с текстом 
/*
Mystring path("ksusha");
Mystring result=addTxtExtension(path);
*/


     return 0;
}