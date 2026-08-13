#include<stdio.h>
int main()
{
    int stops;
    scanf("%d",&stops);

    int enter[stops], leave[stops];
    int remain = 0, highest = 0;

    for(int i = 0; i < stops; i++)
    {
        scanf("%d  %d", &leave[i], &enter[i]);
    }

   
    for(int i = 0; i < stops; i++)
    {
        remain = remain - leave[i];   
        remain = remain + enter[i];   

        if(remain > highest)
        {
            highest = remain;         
        }
    }

    printf("%d\n", highest);
    return 0;
}
