#include<bits/stdc++.h>
using namespace std;
int main()
{
    int t;
    cin>>t;
    for(int i=1;i<=t;i++)
    {
        
        int a[4];
        for(int i=0;i<4;i++)
        {
            cin>>a[i];
        }
        
int first=a[0];
int second=a[2];
for(int i=0;i<2;i++)
{
    if(a[i]>first)
     first=a[i];
}
for(int i=2;i<4;i++)
{
       if(a[i]>second)
       second=a[i];
}
       sort(a,a+4);
        int max1=a[3];
        int max2=a[2]; 
        if(((first==max1)&&(second==max2))||((first==max2)&&(second==max1)))
        cout<<"YES\n";
        else
        cout<<"No\n";
       
    }
} 