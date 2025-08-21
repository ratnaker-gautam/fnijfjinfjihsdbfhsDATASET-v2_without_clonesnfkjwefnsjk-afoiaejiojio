//Falcon-180B DATASET v1.0 Category: Recursive ; Style: optimized
#include <stdio.h>
#include <stdlib.h>

#define MAX 100

int stack[MAX];
int top = -1;

void push(int x)
{
    if (top >= (MAX - 1))
        printf("\nStack Overflow");
    else
    {
        top++;
        stack[top] = x;
    }
}

int pop()
{
    int x;
    if (top < 0)
        printf("\nStack Underflow");
    else
    {
        x = stack[top];
        top--;
    }
    return x;
}

void add(int a, int b)
{
    push(a);
    push(b);
    int sum = pop() + pop();
    printf("\nSum = %d", sum);
}

void multiply(int a, int b)
{
    push(a);
    push(b);
    int prod = pop() * pop();
    printf("\nProduct = %d", prod);
}

int main()
{
    int choice;
    do
    {
        printf("\n\nMENU");
        printf("\n1.Addition");
        printf("\n2.Multiplication");
        printf("\n3.Exit");
        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
        case 1:
            int num1, num2;
            printf("\nEnter two numbers: ");
            scanf("%d %d", &num1, &num2);
            add(num1, num2);
            break;

        case 2:
            int num3, num4;
            printf("\nEnter two numbers: ");
            scanf("%d %d", &num3, &num4);
            multiply(num3, num4);
            break;

        case 3:
            exit(0);

        default:
            printf("\nWrong choice!! Please try again");
        }
    } while (choice!= 3);

    return 0;
}