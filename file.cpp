#include<bits/stdc++.h>
//cant create an obj with a class having virtual class
//to hav inbuilt constructor in the child class u had to declare,parent class without variables
//hav defaultconstructor
using namespace std;
class user{
    public:
    int userid;
    string emailid;
    string name;
    int is_admin(){
        return 0;
    };
    user(){}
    user(int a,string b,string c){
        userid=a;
        emailid=b;
        name=c;
    }
};

class admin:public user{
    public:
    //int is_admin=1;
    admin(int a,string b,string c){
        userid=a;
        emailid=b;
        name=c;
    }
    int is_admin(){
        return 1;
    }
    
};
class event{
    public:
    int eventid;
    string event_name;
    int tot_capacity;
    event(){}
    event(int a,string b,int c){
        eventid=a;
        event_name=b;
        tot_capacity=c;
    }
};
class ticket{
    
    public:
    int ticketid;
    string status="UNAVAILABLE";
    int userid;
    string username;
    int eventid;
    string eventname;
    int capacity;
    ticket(){}
    ticket(int a,int b,int c){
        ticketid=a;
        userid=b;
        eventid=c;

    }

};
class booking{
    public:
    unordered_map<int,user> mp1;
    unordered_map<int,event> mp2;
    unordered_map<int,ticket>mp3;
    void add_users(int a,string b,string c){
        user usr(a,b,c);
        mp1[a]=usr;
        cout<<"ur used id is:"<<a<<endl;
    }
    void add_event(int a,string b,int c){
        event evn(a,b,c);
        mp2[a]=evn;
        cout<<"ur event id is:"<<a<<endl;
    }

    void add_ticket(int tkt,int userid ,int evntid,int cap){
        //check if that user exists,take the userid
        if(mp1.find(userid)==mp1.end()){
        cout<<"userid not found";
        return;
        }
        user a=mp1[userid];
        
        //check if that event exists,take eventid
        if(mp2.find(evntid)==mp2.end()){
        cout<<"event not found"<<endl;
        return;
        }
        event e=mp2[evntid];
        //RULE 4 chk if capacity if negative
        if(cap<0){
            cout<<"capacity is negative";
            return;
        }
        
        ticket t1(tkt,userid,evntid);
        t1.username=a.name;
        t1.eventname=e.event_name;

        //chk for capacity
       // cout<<"Enter capacity for booking"<<endl;
        t1.capacity=cap;
       // if(t)
        //event e=mp2[evntid];
        if(t1.capacity >e.tot_capacity){
            //RULE2:Booking allowed only when enough
            t1.status="UNAVAILABLE";
            cout<<"seats are not available";


        }
        else{
            //RULE1:nvr exceeds
            e.tot_capacity=e.tot_capacity-t1.capacity;
            //update in mp2
            mp2[evntid]=e;
            t1.status="CONFIRM";
        }
        mp3[t1.ticketid]=t1;

        //if yes status =1
        //stat
    }
    void cancelling(int userid,int eventid,int ticketid){
        if(mp3.find(ticketid)==mp3.end()){
            cout<<"ticket not found"<<endl;
            return;
        }
        ticket t1=mp3[ticketid];
        if(mp2.find(eventid)==mp2.end()){
            cout<<"event not found"<<endl;
            return;
        }
        if(t1.status=="cancelled"){
            cout<<"alr cancelled"<<endl;
            return;
        }
        event e1=mp2[eventid];
        //RULE3:cancelling returns ticket to available pool
        e1.tot_capacity=e1.tot_capacity+t1.capacity;
        t1.capacity=0;
        //RULE 5: confirmed->cancelled
        t1.status="cancelled";
        //update the cancelled ticket 
        mp3[ticketid]=t1;
        mp2[eventid]=e1;
    }
};
int main(){
    int choice;
    booking b;

    do{
        cout<<"Enter choice"<<endl;
        cin>>choice;
        if(choice==1){
            cout<<"adding user"<<endl;
            
            int id;
            string name;
            string email;
            cout<<"enter name id";
            cin>>id;
            cout<<"eneter name";
            cin>>name;
            cout<<"enter mail";
            cin>>email;
            b.add_users(id,name,email);

        }
        if(choice==2){
            cout<<"add event";
            int id;
            string name;
            int cap;
            cout<<"enter event id";
            cin>>id;
            cout<<"enter event_name";
            cin>>name;
            cout<<"enter capacity";
            cin>>cap;
            b.add_event(id,name,cap);


        }
        if(choice==3){
            cout<<"add ticket"<<endl;
            int ticketid;
            int userid;
            int evntid;
            int cap;
            cout<<"enter ticket id";
            cin>>ticketid;
            cout<<"enter user id";
            cin>>userid;
            cout<<"enter event id";
            cin>>evntid;
            cout<<"enter number of seats";
            cin>>cap;
            b.add_ticket(ticketid,userid,evntid,cap);
        }
        if(choice==4){
            cout<<"cancell ticket"<<endl;
            int ticketid;
            int userid;
            int evntid;
            cout<<"enter ticket id";
            cin>>ticketid;
            cout<<"enter user id";
            cin>>userid;
            cout<<"enter event id";
            cin>>evntid;
            
            b.cancelling(userid,evntid,ticketid);

        }
        if(choice==5){
            cout<<"exit";
            return 0;
        }

    }while(choice!=5);
}