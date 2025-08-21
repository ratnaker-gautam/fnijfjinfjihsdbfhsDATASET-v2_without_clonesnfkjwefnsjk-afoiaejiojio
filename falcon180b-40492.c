//Falcon-180B DATASET v1.0 Category: File handling ; Style: puzzling
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<ctype.h>

#define MAX 100
#define TRUE 1
#define FALSE 0

struct node{
    char data[MAX];
    struct node *next;
};

struct node *start = NULL;

void push(char str[]){
    int i = 0;
    struct node *newnode = (struct node*)malloc(sizeof(struct node));
    struct node *temp = start;

    if(start == NULL){
        start = newnode;
        strcpy(newnode->data,str);
        newnode->next = NULL;
        return;
    }

    while(temp!= NULL && strcmp(temp->data,str)!= 0){
        temp = temp->next;
    }

    if(temp == NULL){
        newnode->data[0] = '\0';
        newnode->next = NULL;
        temp->next = newnode;
    }
}

void pop(){
    char str[MAX];
    struct node *temp = start;

    if(start == NULL){
        printf("\nStack is empty\n");
        return;
    }

    if(start->next == NULL){
        printf("\nPopped element is: %s\n",start->data);
        free(start);
        start = NULL;
        return;
    }

    while(temp->next->next!= NULL){
        temp = temp->next;
    }

    strcpy(str,temp->next->data);
    free(temp->next);
    temp->next = NULL;

    printf("\nPopped element is: %s\n",str);
}

void display(){
    struct node *temp = start;

    if(start == NULL){
        printf("\nStack is empty\n");
        return;
    }

    printf("\nStack elements are:\n");
    while(temp!= NULL){
        printf("%s\n",temp->data);
        temp = temp->next;
    }
}

int isempty(){
    return start == NULL;
}

int isfull(){
    struct node *temp = (struct node*)malloc(sizeof(struct node));

    if(temp == NULL){
        return TRUE;
    }else{
        free(temp);
        return FALSE;
    }
}

int main(){
    char choice;
    while(TRUE){
        printf("\n\n1.Push\n2.Pop\n3.Display\n4.Exit\n");
        printf("\nEnter your choice: ");
        scanf("%c",&choice);

        switch(choice){
            case '1':
                char str[MAX];
                printf("\nEnter the string to be pushed: ");
                scanf("%s",str);
                push(str);
                break;

            case '2':
                pop();
                break;

            case '3':
                display();
                break;

            case '4':
                exit(0);

            default:
                printf("\nInvalid choice\n");
        }
    }

    return 0;
}