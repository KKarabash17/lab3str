#pragma once 
enum NotificationType{
    SYSTEM,
    MESSAGE,
    APP
};
enum Severity{
    NORMAL,
    URGENT
};
struct Notification{
long long timestamp;
NotificationType type; 
union {
    struct{
    char message[64];
     Severity severity;
    } system;
    struct {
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
Notification make_system(long long ts, const char* msg, Severity sev);
Notification make_message(long long ts, const char* contact, const char* text);
Notification make_app(long long ts, const char* app, const char* title, const char* text);
void print_notification(const Notification& n);
int count_by_type(Notification* arr, int n, NotificationType type);

class NotificationIterator;
class NotificationQueue{
    Notification* data;
    int capacity;
    int head;
    int tail;
    int count;
    public:
    friend class NotificationIterator;
    NotificationQueue():capacity(10), head(0), tail(0), count(0){
        data=new Notification[capacity];
    }
    ~NotificationQueue();
    int size();
    void push(const Notification& n);
    Notification pop();
    NotificationIterator begin();
    NotificationIterator end();

};
class NotificationIterator{
    NotificationQueue* queue;
    int index;
    public:
    NotificationIterator(NotificationQueue* q, int ind);
    Notification& operator*() const;
    NotificationIterator& operator ++();
    bool operator!=(const NotificationIterator& other) const;
};
class NotificationPriorQueue{
struct Entry{
    Notification notification;
    int insOrder;
};
Entry* data;
int capacity;
int count;
int inserCounter;
int typePrior(const Notification& n) const{
    if(n.type==MESSAGE) return 2;
    if(n.type==SYSTEM) return 1;
    return 0;
}
bool higherPrior(const Entry& a, const Entry& b) const{
    bool aUrgent=(a.notification.type==SYSTEM && a.notification.data.system.severity==URGENT);
     bool bUrgent=(b.notification.type==SYSTEM&& b.notification.data.system.severity==URGENT);
     if(aUrgent!=bUrgent) return aUrgent;
     if(a.notification.timestamp!=b.notification.timestamp)
     return a.notification.timestamp<b.notification.timestamp;
     if(!aUrgent){
        int ap=typePrior(a.notification);
         int bp=typePrior(b.notification);
         if(ap!=bp) return ap>bp;
     }
      return a.insOrder<b.insOrder;
}
public:
NotificationPriorQueue();
~NotificationPriorQueue();
void push(const Notification& n);
Notification pop();
int size() const;
};