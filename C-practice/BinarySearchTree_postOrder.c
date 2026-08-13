#include<stdio.h>
#include<stdlib.h>
struct node{
    int data;
    struct node *left;
    struct node *right;
};
struct node *create(int num)
{
    struct node *newnode=(struct node*)malloc(sizeof(struct node));
    newnode->data=num;
    newnode->left=NULL;
    newnode->right=NULL;
    return newnode;
}
void printInorder(struct node *root)
{
    if(root==NULL)
    return;
    
    printInorder(root->left);
    printInorder(root->right);
    printf("%d ",root->data); 
}
int main()
{
 struct node *root=create(10);
 root->left=create(20);
 root->right=create(30);
 root->left->left=create(40);
 root->left->right=create(50);
 root->right->right=create(60);
 root->right->right->right=create(80);
 printInorder(root);
 return 0;
}
