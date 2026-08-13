#include<iostream>
using namespace std;
int main()
{
    char ch;
    int num1,num2;
    cout<<"Please enter your operation(+,-,*,/): ";
    cin>>ch;
    cout<<"Please enter the two numbers: ";
    cin>>num1>>num2;
    switch(ch)
    {
    case '+':
        cout<<"sum of the numbers: "<<num1+num2<<endl;
        break;
    case '-':
        cout<<"substitution of the numbers: "<<num1-num2<<endl;
        break;
    case '*':
        cout<<"multiplication of the numbers: "<<num1*num2<<endl;
        break;
    case '/':
        cout<<"division of the numbers: "<<num1/num2<<endl;
        break;
    default:
        cout<<"This is not a right operation"<<endl;
    }
}
