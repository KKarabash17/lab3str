#include "notification.hpp"
#include <iostream>
#include <stdexcept>
#include <cstring>

using namespace std;

Notification make_system(long long ts, const char*msg, Severity sev){
    Notification n;
    n.timestamp=ts;
    n.type=SYSTEM;
    n.data.system.severity=sev;
    // TODO: std::strncpy чтобы не было переполнения, но при этом нужно автоматические вычислять размер через sizeof
    strncpy(n.data.system.message, msg, sizeof(n.data.system.message) - 1);
    n.data.system.message[sizeof(n.data.system.message) - 1] = '\0';
    return n;
}
Notification make_message(long long ts, const char* contact, const char* text) {
    Notification n;
    n.timestamp = ts;
    n.type = MESSAGE;
    strncpy(n.data.msg.contact, contact, sizeof(n.data.msg.contact) - 1);
    n.data.msg.contact[sizeof(n.data.msg.contact) - 1] = '\0';
    strncpy(n.data.msg.text, text, sizeof(n.data.msg.text) - 1);
    n.data.msg.text[sizeof(n.data.msg.text) - 1] = '\0';
    return n;
}
Notification make_app(long long ts, const char* app, const char* title, const char* text) {
    Notification n;
    n.timestamp = ts;
    n.type = APP;
    strncpy(n.data.app.app_name, app, sizeof(n.data.app.app_name) - 1);
    n.data.app.app_name[sizeof(n.data.app.app_name) - 1] = '\0';
    strncpy(n.data.app.title, title, sizeof(n.data.app.title) - 1);
    n.data.app.title[sizeof(n.data.app.title) - 1] = '\0';
    strncpy(n.data.app.text, text, sizeof(n.data.app.text) - 1);
    n.data.app.text[sizeof(n.data.app.text) - 1] = '\0';
    return n;
}
void print_notification(const Notification& n) {
    std::cout << "[t=" << n.timestamp << "] ";
    switch (n.type) {
        case SYSTEM:
            cout << (n.data.system.severity == URGENT ? "[URGENT] " : "[system] ")
                      << n.data.system.message << '\n';
            break;
        case MESSAGE:
            cout << "[msg от " << n.data.msg.contact << "] "
                      << n.data.msg.text << '\n';
            break;
        case APP:
            cout << "[" << n.data.app.app_name << "] "
                      << n.data.app.title << ": " << n.data.app.text << '\n';
            break;
    }
}

int count_by_type(Notification* arr, int n, NotificationType type) {
    int count = 0;
    for (int i = 0; i < n; i++)
        if (arr[i].type == type) count++;
    return count;
}
NotificationQueue::~NotificationQueue(){
    delete [] data;
}
    int NotificationQueue::size(){
        return count;
    }
    void NotificationQueue::push(const Notification& n){
        if(count==capacity){
            int oldCapacity=capacity;
            capacity*=2;
        Notification* newData=new Notification[capacity];
        for(int i=0;i<count;i++)
            newData[i]=data[(head+i)%oldCapacity];
            delete [] data;
            data=newData;
            head=0;
            tail=count;
        }
        data[tail]=n;
        tail=(tail+1)%capacity;
        count++;
    }
    NotificationIterator::NotificationIterator(NotificationQueue* q, int ind)
    :queue(q), index(ind){}
    bool NotificationIterator::operator!=(const NotificationIterator& other) const{
        return index!=other.index;
    }
    Notification NotificationQueue::pop(){
        if(count==0){
            throw std::underflow_error("Пустой");
        }
        Notification n= data[head];
        head=(head+1)% capacity;
        count--;
        return n;
    }
    Notification& NotificationIterator::operator*()const{
        return queue->data[(queue->head+index)% queue->capacity];
    }
    NotificationIterator& NotificationIterator::operator++() {
        ++index;
        return *this;
    }
    NotificationIterator NotificationQueue::begin(){
        return NotificationIterator(this,0);
    }
    NotificationIterator NotificationQueue::end(){
        return NotificationIterator(this,count);
    }
//NotificationPriorQueue
NotificationPriorQueue::NotificationPriorQueue()
:capacity(10), count(0), inserCounter(0){
    data=new Entry[capacity];
}
NotificationPriorQueue::~NotificationPriorQueue(){
    delete[] data;
}
int NotificationPriorQueue::size()const{
    return count;
}
void NotificationPriorQueue::push(const Notification& n) {
    if (count == capacity) {
        int oldCapacity = capacity;
        capacity *= 2;
        Entry* newData = new Entry[capacity];
        for (int i = 0; i < count; i++) newData[i] = data[i];
        delete[] data;
        data = newData;
    }
    data[count].notification = n;
    data[count].insOrder = inserCounter++;
    count++;
}
Notification NotificationPriorQueue::pop() {
    if (count == 0) throw std::underflow_error("Queue is empty");
    int best = 0;
    for (int i = 1; i < count; i++)
        if (higherPrior(data[i], data[best])) best = i;
    Notification result = data[best].notification;
    for (int i = best; i < count - 1; i++) data[i] = data[i + 1];
    count--;
    return result;
}