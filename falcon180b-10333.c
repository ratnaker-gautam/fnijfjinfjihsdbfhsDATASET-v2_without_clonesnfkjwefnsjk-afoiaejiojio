//Falcon-180B DATASET v1.0 Category: Networking ; Style: statistical
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<ctype.h>
#include<math.h>
#include<time.h>
#include<stdbool.h>
#include<limits.h>
#include<float.h>
#include<assert.h>
#include<errno.h>
#include<complex.h>
#include<tgmath.h>

#define MAX 100

struct node{
    int data;
    struct node* next;
}*head=NULL;

void push(int x){
    struct node* temp= (struct node*)malloc(sizeof(struct node));
    temp->data=x;
    temp->next=NULL;
    if(head==NULL){
        head=temp;
        return;
    }
    struct node* p=head;
    while(p->next!=NULL){
        p=p->next;
    }
    p->next=temp;
    return;
}

int pop(){
    int x;
    struct node* temp;
    if(head==NULL){
        printf("\n Stack Underflow");
        exit(0);
    }
    temp=head;
    head=head->next;
    x=temp->data;
    free(temp);
    return x;
}

int peek(){
    if(head==NULL){
        printf("\n Stack is Empty");
        exit(0);
    }
    return head->data;
}

void display(){
    struct node* p=head;
    if(head==NULL){
        printf("\n Stack is Empty");
        return;
    }
    printf("\n Stack elements are: ");
    while(p!=NULL){
        printf("%d ",p->data);
        p=p->next;
    }
}

int main(){
    int ch,x;
    while(1){
        printf("\n 1. Push");
        printf("\n 2. Pop");
        printf("\n 3. Peek");
        printf("\n 4. Display");
        printf("\n 5. Exit");
        printf("\n Enter your choice: ");
        scanf("%d",&ch);
        switch(ch){
            case 1:
                printf("\n Enter the element to be pushed: ");
                scanf("%d",&x);
                push(x);
                break;
            case 2:
                x=pop();
                printf("\n The popped element is: %d",x);
                break;
            case 3:
                x=peek();
                printf("\n The topmost element is: %d",x);
                break;
            case 4:
                display();
                break;
            case 5:
                exit(0);
            default:
                printf("\n Invalid choice");
        }
    }
    return 0;
}