#include<iostream>
using namespace std;
int main()
{
    int size;
    cout<<"Enter the size of the array: ";
    cin>>size;
    int arr[size];
    cout<<"\n"<<"Now enter the elements of the array: ";
    for(int i=1;i<=size;i++)
    {
        cin>>arr[i];
    }int temp;
    for(int i=1;i<=size-1;i++)
    {
        for(int j=1;j<=size-1;j++)
        {
            if(arr[j]>arr[j+1])
            {
                temp=arr[j];
                arr[j]=arr[j+1];
                arr[j+1]=temp;
            }
        }
    }for(int i=1;i<=size;i++)
    {
        cout<<arr[i]<<" ";
    }cout<<endl;
}