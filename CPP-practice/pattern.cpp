#include<iostream>
using namespace std;
int main()
{
    int num=4;
    char ch='A';
    for(int i=1;i<=num;i++)
    {
       for(int k=1;k<i;k++) //printing space
       {
        cout<<" ";
       }
        for(int j=num;j>=i;j--)
        {
            cout<<ch;
        }ch++;
        cout<<endl;
    }
} 
