#include<iostream>
using namespace std;
int main()
{
    int num;
    cout<<"Please enter the year : ";
    cin>>num;
    if(num%4==0 && num%100!=0)
        cout<<"This is a leap year!"<<endl;
    else if(num%400==0)
        cout<<"This is a leap year!"<<endl;
    else
        cout<<"This is not a leap year."<<endl;
}
