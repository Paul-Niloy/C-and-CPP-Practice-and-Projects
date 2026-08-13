#include<stdio.h>
#include<stdlib.h>
struct node
{
    float A;
    char B;
    struct node *C;
};
int main()
{
    struct node *n1,*n2,*n3,*n4;
    n1=(struct node*)malloc(sizeof(struct node));
     n2=(struct node*)malloc(sizeof(struct node));
      n3=(struct node*)malloc(sizeof(struct node));
       n4=(struct node*)malloc(sizeof(struct node));
   n1->A=10;
   n1->B='A';
   n1->C=n2;
    n2->A=20;
   n2->B='B';
   n2->C=n3;
    n3->A=30;
   n3->B='C';
   n3->C=n4; 
   n4->A=40.0;
   n4->B='D';
   n4->C=NULL;
   struct node *start=n1;
   struct node *i=start;
   printf("Linked list: \n");
   while(i!=NULL)
   {
    printf("%.1f  %c\n",i->A,i->B);
    i=i->C;
   }
   struct node *newnode;//create newnode
   newnode=(struct node*)malloc(sizeof(struct node));
   newnode->A=50;
   newnode->B='E';
   newnode->C=NULL;
   /*
   //insert the newnode at the beginning of the linked list
   newnode->C=start;
   start=newnode;
   i=start;
   printf("Linked list after insertion at the beginning: \n");
   while(i!=NULL)
   {
    printf("%.1f  %c\n",i->A,i->B);
    i=i->C;
   } 
   */
   //insert the newnode at the last of the linked list
   i=start;
   while(i->C!=NULL)
   {
    i=i->C;
   }
   i->C=newnode;
    i=start;
    printf("Linked list after insertion at the last: \n");
   while(i!=NULL)
   {
    printf("%.1f  %c\n",i->A,i->B);
    i=i->C;
   } 
   
}