#include<cassert>
#include "../src/notification.hpp"
#include<iostream>
void test_urgent_sys_first(){
NotificationPriorQueue q;
q.push(make_message(1000,"Ксения","hI"));
q.push(make_system(2000,"Critical",URGENT));
 Notification first=q.pop();
 assert(first.type==SYSTEM);
 assert(first.data.system.severity==URGENT);
}
void test_earlier_timestamp_first(){
    NotificationPriorQueue q;
    q.push(make_app(3000,"Instagramm","title","text"));
    q.push(make_message(1000,"Ivan","Hi"));
    Notification first=q.pop();
    assert(first.type==MESSAGE);
    assert(first.timestamp==1000);
}
void test_same_timestamp_prior(){
    NotificationPriorQueue q;
    q.push(make_app(1000,"Instagramm","title","text"));
    q.push(make_system(1000,"Info", NORMAL));
    q.push(make_message(1000,"Ksenia","Hi"));
    assert(q.pop().type==MESSAGE);
    assert(q.pop().type==SYSTEM);
    assert(q.pop().type==APP);
}
void test_insert_order(){
    NotificationPriorQueue q;
    q.push(make_message(1000, "Alice","первый"));
    q.push(make_message(1000, "Bob", "второй"));

    Notification first = q.pop();
    assert(first.data.msg.contact[0] == 'A'); 
}
int main() {
    test_urgent_sys_first();
    test_earlier_timestamp_first();
    test_same_timestamp_prior();
    test_insert_order();
    std::cout << "Тесты завершены успешно\n";
}