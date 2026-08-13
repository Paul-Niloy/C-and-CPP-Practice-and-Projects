#include<stdio.h>
int main()
{
    printf("plesae enter the size of the array : ");
    int size;
    scanf("%d",&size);
    int arr[size];
    printf("Please enter the elements of the array: ");
    for(int i=1;i<=size;i++)
    {
        scanf("%d",&arr[i]);
    }printf("Array you created : ");
    for(int i=1;i<=size;i++)
    {
        printf("%d ",arr[i]);
    }printf("\n");
    int temp,start,end;
    start=1,end=size;
    while(start<end)
    {
        temp=arr[start];
        arr[start]=arr[end];
        arr[end]=temp;
        start++;end--;
    }printf("Reverse of the array : ");
    for(int i=1;i<=size;i++)
    {
        printf("%d ",arr[i]);
    }printf("\n");
}