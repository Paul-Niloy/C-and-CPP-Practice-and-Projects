#include<iostream>
using namespace std;
int main()
{
    int num=4;
    for(int i=1;i<=num;i++)
    {
        for(int j=num;j>i;j--)
        {
            cout<<" ";
        }
        for(int k=1;k<=(i*2)-1;k++)
        {
            cout<<"*";
        }cout<<endl;
    }
     for(int i=num-1;i>=1;i--)
    {
        for(int j=num;j>i;j--)
        {
            cout<<" ";
        }
        for(int k=1;k<=(i*2)-1;k++)
        {
            cout<<"*";
        }cout<<endl;
    }
}