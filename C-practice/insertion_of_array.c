#include<stdio.h>
int main()
{
    int size;
    scanf("%d",&size);
    int arr[size];
    for(int i=0;i<size;i++)
    {
        scanf("%d",&arr[i]);
    }int number,position;
    scanf("%d %d",&number,&position);
    size=size+1;
    for(int i=size-1;i>position;i--)
    {
        arr[i]=arr[i-1];
    }arr[position]=number;
    for(int i=0;i<size;i++)
    {
        printf("%d ",arr[i]);
    }
}
