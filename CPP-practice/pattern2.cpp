#include<iostream>
using namespace std;
int main()
{
    int num=4;
    for(int i=1;i<=num;i++)
    {
        for(int j=num;j>i;j--)//printing space
        {
            cout<<" ";
        }
        for(int k=1;k<=i;k++)
        {
            cout<<k;
        }
        for(int m=i-1;m>=1;m--)
        {
            cout<<m;
        }cout<<endl;
    }
}