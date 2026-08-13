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

        cout<<"*"; // প্রথম তারকা

        if(i!=1)
        {
            // মাঝের ফাঁকা জায়গা
            for(int k=1;k<(i-1)*2;k++)
            {
                cout<<" ";
            }
            cout<<"*"; // শেষ তারকা
        }
        cout<<endl;
    }
    return 0;
}
