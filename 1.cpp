#include <iostream>
#include<string>
#include<algorithm>
using namespace std;

struct Cow {
    int id;
    int x,y;
};

/*
bool cmp(Cow &a,Cow &b){
    return a.x>b.x;
}
    */
int main(){


    Cow cow[4]={{1,3,2},{2,4,3},{3,1,1},{4,2,4}};
     
    /*
    auto cmp=[](Cow &a,Cow &b){
        return a.x>b.x;
    };
    */ 

    sort(cow,cow+4,[](Cow &a,Cow &b){return a.x>b.x;});
    for(int i=0;i<4;i++){
        cout<<cow[i].id<<" "<<cow[i].x<<" "<<cow[i].y<<"\n";
    }
    return 0;
}
//把奶牛按照x的从大到小进行排序
