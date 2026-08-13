#include<iostream>
using namespace std;
int main()
{
    int total=0,num,i;
    cout<<"please enter a positive number : ";
    cin>>num;
    if(num==1)
        total++;
    for(i=2;i<num;i++)
    {
        if((num%i)==0)
            total++;
    }
    if(num<1)
cout<<"This is not a positive number"<<endl;
else if(total==0)
        cout<<"This is a prime number"<<endl;
else
    cout<<"This is not a prime number"<<endl;
}
