#include<stdio.h>
int main()
{
    int size1,size2;
    scanf("%d %d",&size1,&size2);
    int arr1[size1],arr2[size2];
    for(int i=0;i<size1;i++)
    {
        scanf("%d",&arr1[i]);
    }
    for(int i=0;i<size2;i++)
    {
        scanf("%d",&arr2[i]);
    }
    int size=size1+size2;
    int arr[size];
    for(int i=0;i<size1;i++)
    {
        arr[i]=arr1[i];
    }
    for(int i=0;i<size2;i++)
    {
        arr[size1+i]=arr2[i];
    }
    for(int i=0;i<size;i++)
    {
        printf("%d ",arr[i]);
    }printf("\n");
}