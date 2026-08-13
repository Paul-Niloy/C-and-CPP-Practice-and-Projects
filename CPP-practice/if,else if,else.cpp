#include<iostream>
using namespace std;
int main()
{
    int num;
    cout<<"please enter any number: ";
    cin>>num;
    if(num>0)
        cout<<"This is a positive number!"<<endl;
    else if(num<0)
        cout<<"This is a negative number !"<<endl;
    else
        cout<<"The number is zero !"<<endl;
}
