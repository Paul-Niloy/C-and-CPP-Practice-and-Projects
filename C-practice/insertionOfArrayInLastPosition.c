#include<stdio.h>
int main()
{
    int num;
    scanf("%d",&num);
    int arr[num];
    for(int i=1;i<=num;i++)
    {
        scanf("%d",&arr[i]);
    }int number;
    scanf("%d",&number);
    num=num+1;
    arr[num]=number;
    for(int i=1;i<=num;i++)
    {
        printf("%d ",arr[i]);
    }
}