#include<iostream>
using namespace std;
int main()
{
    int num,sum=0;
    cout<<"Please enter the range of the series: ";
    cin>>num;
    for(int i=1;i<=num;i++)
    {
        sum=sum+i;
    }
    cout<<"Sum of the numbers from 1 to "<<num<<": "<<sum<<endl;
}
