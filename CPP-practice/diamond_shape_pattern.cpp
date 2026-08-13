#include<iostream>
using namespace std;
int main()
{
    int num=4;
    for(int i=1;i<=num;i++ )
    {
        // leading space
        for(int j=num;j>i;j--)
        {
            cout<<" ";
        }

        cout<<"*"; 

        if(i!=1)
        {
            
            for(int k=1;k<(i-1)*2;k++)
            {
                cout<<" ";
            }
            cout<<"*"; 
        }
        cout<<endl;
    }
    for(int i=num-1;i>=1;i--)
    {
   for(int j=num;j>i;j--)
    {
      cout<<" "; 
    }
    cout<<"*";
     if(i!=1)
        {
            for(int k=1;k<(i-1)*2;k++)
            {
                cout<<" ";
            }
            cout<<"*"; 
        }
        cout<<endl;
   
    }
}
