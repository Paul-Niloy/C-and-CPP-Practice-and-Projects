#include<iostream>
using namespace std;
int main()
{
    int num,i;
    cout<<"please enter the last number of the series : ";
    cin>>num;
    int sum=0;
    for(i=1;i<=num;i++)
    {
        sum=sum+i;
    }
    cout<<"sum of the numbers from 1 to "<<num<<" = "<<sum<<endl;

}
