#include<iostream>
using namespace std;
int main()
{
    int num;
    cout<<"Please enter any number : ";
    cin>>num;
    if(num<0)
        cout<<"Absolute value of the nuber: "<<(-num)<<endl;
    else
        cout<<"Absolute value of the number : "<<num<<endl;
}
