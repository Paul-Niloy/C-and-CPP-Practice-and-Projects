#include<iostream>
using namespace std;
int main()
{
    int line,i,j;
    cout<<"Pllease enter the number of lines of the pattern : ";
    cin>>line;
    for(i=1;i<=line;i++)
    {
        for(j=1;j<=i;j++)
        {
            cout<<" "<<j;
        }cout<<endl;
    }
}
