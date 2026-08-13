#include<stdio.h>
int main()
{
    int size;
    scanf("%d",&size);
    int arr[size];
    for(int i=0;i<size;i++)
    {
        scanf("%d",&arr[i]);
    }int position;
    scanf("%d",&position);
    if(position<0 || position>=size)
        printf("This position is out of the size of the array\n");
    else{
    for(int i=position;i<size-1;i++)
    {
        arr[i]=arr[i+1];
    }size=size-1;
    for(int i=0;i<size;i++)
    {
        printf("%d ",arr[i]);
    }}
}
