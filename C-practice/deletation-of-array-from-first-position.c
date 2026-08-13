#include<stdio.h>
int main()
{
    int size;
    scanf("%d",&size);
    int arr[size];
    for(int i=1;i<=size;i++)
    {
        scanf("%d",&arr[i]);
    }
   for(int i=1;i<size;i++)
    {
        arr[i]=arr[i+1];
    }
    size=size-1;
    for(int i=1;i<=size;i++)
    {
        printf("%d ",arr[i]);
    }
}