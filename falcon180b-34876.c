//Falcon-180B DATASET v1.0 Category: Educational ; Style: satisfied
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<math.h>

#define MAX 100

int top=-1;

struct Stack
{
    char data[MAX];
    int top;
};

void push(struct Stack *s,char element)
{
    if(isfull(s))
        printf("\nStack Overflow");
    else
    {
        s->data[++(s->top)]=element;
        printf("\n%c pushed into the stack",element);
    }
}

void pop(struct Stack *s)
{
    if(isempty(s))
        printf("\nStack Underflow");
    else
    {
        printf("\n%c popped from the stack",s->data[s->top--]);
    }
}

int isempty(struct Stack s)
{
    return s.top==-1;
}

int isfull(struct Stack s)
{
    return s.top==MAX-1;
}

void display(struct Stack s)
{
    int i;
    if(isempty(s))
        printf("\nStack is empty");
    else
    {
        printf("\nElements in the stack are:");
        for(i=s.top;i>=0;i--)
            printf(" %c",s.data[i]);
    }
}

void main()
{
    struct Stack s;
    s.top=-1;
    int ch,element;
    while(1)
    {
        printf("\n\nEnter 1 to push an element");
        printf("\nEnter 2 to pop an element");
        printf("\nEnter 3 to display the stack");
        printf("\nEnter 4 to exit");
        scanf("%d",&ch);
        switch(ch)
        {
            case 1:
                printf("\nEnter the element to be pushed:");
                scanf("%c",&element);
                push(&s,element);
                break;
            case 2:
                pop(&s);
                break;
            case 3:
                display(s);
                break;
            case 4:
                exit(0);
            default:
                printf("\nInvalid choice");
        }
    }
}