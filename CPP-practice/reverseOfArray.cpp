#include<iostream>
using namespace std;
int main()
{
    int size;
    cin>>size;
    int arr[size];
    cout<<"please enter the value of the array : ";
    for(int i=1;i<=size;i++)
    {
        cin>>arr[i];
    }cout<<endl;
    cout<<"Array you created : ";
    for(int i=1;i<=size;i++)
    {
        cout<<arr[i]<<" ";
    }cout<<endl;
    int start=1,end=size;
    while(start<end)
    {
        swap(arr[start],arr[end]);
        start++;end--;
    }cout<<"Reverse of the array : ";
    for(int i=1;i<=size;i++)
    {
        cout<<arr[i]<<" ";
    }cout<<endl;
}