#include<iostream>
#include<iomanip>
using namespace std;
int main()
{
    float num1,num2,sum;
    cout<<"enter two numbers : ";
    cin>>num1>>num2;
    sum=num1+num2;
    //cout<<showpoint;
    cout<<fixed;
    cout<<setprecision(2);
    cout<<"sum = "<<sum<<endl;
    float sub=num1-num2;
    cout<<"substraction = "<<sub<<endl;
    float multi=num1*num2;
    cout<<"multiplication = "<<multi<<endl;
    float div=num1/num2;
    cout<<"division = "<<div<<endl;
}
