#include<stdio.h>
int main()
{
    int size;
    scanf("%d",&size);
    int arr[size];
    for(int i=1;i<=size;i++)
    {
        scanf("%d",&arr[i]);
    }int number;
    scanf("%d",&number);
    size=size+1;
    for(int i=size;i>1;i--)
    {
        arr[i]=arr[i-1];
    }arr[1]=number;
    for(int i=1;i<=size;i++)
{
    printf("%d ",arr[i]);
}
}