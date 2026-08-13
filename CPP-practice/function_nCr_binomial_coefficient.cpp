#include<iostream>
using namespace std;
int factorial(int number)
{
    int fact=1;
    for(int i=1;i<=number;i++)
    {
        fact=fact*i;
    }return fact;
}
int nCr(int a,int b)
{
 int fact_a=factorial(a);
 int fact_b=factorial(b);
 int fact_aMinusb=factorial(a-b);
 return fact_a/(fact_b*fact_aMinusb);
}
int main()
{
    int num1,num2;
    cout<<"please enter the two numbers : ";
    cin>>num1>>num2;
    cout<<"result = "<<nCr(num1,num2)<<endl;
}