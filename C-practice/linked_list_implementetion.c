#include<stdio.h>
#include<stdlib.h>
struct student
{
int id;
struct student *next;
};
struct student *start=NULL;
void printlinkedlist()
{
    printf("Linked list: ");
    struct student *i=start;
    while(i!=NULL)
    {
        printf("%d ",i->id);
        i=i->next;
    }
    printf("\n");
}
void insertbegin()
{
   int value;
   printf("Enter the data part: ");
   scanf("%d",&value);
   struct student *newnode;
   newnode=(struct student*)malloc(sizeof(struct student));
   newnode->id=value;
   newnode->next=NULL; 
   newnode->next=start;
   start=newnode;
}
void insertlast()
{
   int value;
   printf("Enter the data part: ");
   scanf("%d",&value);
   struct student *newnode;
   newnode=(struct student*)malloc(sizeof(struct student));
   newnode->id=value;
   newnode->next=NULL;
   if(start==NULL)
    start=newnode;
   else
   {
     struct student *i=start;
   while(i->next!=NULL)
   {
       i=i->next;
   }
   i->next=newnode;   
   }
  
}
void insertany()
{
  int value;
   printf("Enter the data part: ");
   scanf("%d",&value);
   /*int number;
   printf("After which number you want to insert: ");
   scanf("%d",&number); */
   struct student *newnode;
   newnode=(struct student*)malloc(sizeof(struct student));
   newnode->id=value;
   newnode->next=NULL; 
   if(start==NULL)
   {
     printf("Initially no node. So inserting at begin\n");
     start=newnode;   
   }
   
   else
   {
    int number;
   printf("After which number you want to insert: ");
   scanf("%d",&number);
    struct student *i=start;
   while(i->id!=number)
   {
       i=i->next;
   }
   newnode->next=i->next;
   i->next=newnode;  
   }
}
int main()
{
   insertany();
   insertlast();
   insertbegin();
    printlinkedlist();
}