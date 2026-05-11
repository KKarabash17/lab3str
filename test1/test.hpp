#pragma once
enum NotificationType{//перечисление для типа уведомлений
    SYSTEM,
    MESSAGE,
    APP
};
enum Severity{//уровень серьезности уведомлений 
    NORMAL,
    URGENT
};
struct Notification{
long long timestamp;//время
NotificationType type; //тип определяет что будет в uinon
union {
    struct{ // системное 
    char message[64];
     Severity severity;
    } system;
    struct {//мгновенное сообщение 
        char contact[64];
        char text[128];
    }msg;
    struct {
        char app_name[64];
        char title[64];
        char text[128];
    }app;
} data;

};