#include<iostream>
using namespace std;
int main()
{
    int num;
    cout<<"Please enter your number : ";
    cin>>num;
    if(num>100 && num<0)
        cout<<"Invalid number !"<<endl;
    else if(num<=100 && num>=80)
        cout<<"Grade : A+"<<endl;
    else if(num<=79 && num>=70)
        cout<<"Grade : A"<<endl;
        else if(num<=69 && num>=60)
        cout<<"Grade : A-"<<endl;
        else if(num<=59 && num>=50)
        cout<<"Grade : B"<<endl;
         else if(num<=49 && num>=40)
        cout<<"Grade : C"<<endl;
        else if(num<=40 && num>=33)
        cout<<"Grade : D"<<endl;
        else
            cout<<"Fail."<<endl<<"Good luck for next time !"<<endl;
}
