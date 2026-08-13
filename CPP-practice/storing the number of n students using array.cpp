#include<iostream>
using namespace std;
int main()
{
    int num,i;
    cout<<"Please enter the number of students : ";
    cin>>num;
    int number[num];
    for(int i=1;i<=num;i++)
    {
        cout<<"Please enter the number of student"<<" "<< i<<" : ";
        cin>>number[i];
    }
    for(i=1;i<=num;i++)
    {
        cout<<"number of student"<<" "<< i <<" : "<<number[i]<<endl;
    }
}

