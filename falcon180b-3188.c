//Falcon-180B DATASET v1.0 Category: Recursive ; Style: scalable
#include<stdio.h>
#include<stdlib.h>
#include<string.h>

#define MAX 100

typedef struct stack
{
    char data[MAX];
    int top;
}stack;

void push(stack *s, char element)
{
    if(s->top == MAX-1)
    {
        printf("Stack is full\n");
        return;
    }
    else
    {
        s->data[++(s->top)] = element;
        printf("%c pushed into stack\n", element);
    }
}

char pop(stack *s)
{
    char element;
    if(s->top == -1)
    {
        printf("Stack is empty\n");
        exit(0);
    }
    else
    {
        element = s->data[s->top--];
        printf("%c popped from stack\n", element);
        return element;
    }
}

void display(stack s)
{
    if(s.top == -1)
    {
        printf("Stack is empty\n");
    }
    else
    {
        printf("Stack elements are:\n");
        for(int i=s.top; i>=0; i--)
        {
            printf("%c\n", s.data[i]);
        }
    }
}

int main()
{
    stack s;
    s.top = -1;
    char choice;
    do
    {
        printf("Enter 1 to push an element\n");
        printf("Enter 2 to pop an element\n");
        printf("Enter 3 to display the stack\n");
        printf("Enter 4 to exit\n");
        scanf("%c", &choice);
        switch(choice)
        {
            case '1':
                char element;
                printf("Enter the element to be pushed: ");
                scanf("%c", &element);
                push(&s, element);
                break;
            case '2':
                element = pop(&s);
                printf("Popped element is: %c\n", element);
                break;
            case '3':
                display(s);
                break;
            case '4':
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice\n");
        }
    }while(choice!= '4');
    return 0;
}