#include<iostream>
using namespace std;
int minimum(int a,int b){
    if(a<b)
    return a;
    else 
    return b;
}
int main()
{
    int num1,num2;
cout<<"please enter the two numbers: ";
cin>>num1>>num2;
cout<<endl<<"minimum of the numbers = "<<minimum(num1,num2)<<endl;
}