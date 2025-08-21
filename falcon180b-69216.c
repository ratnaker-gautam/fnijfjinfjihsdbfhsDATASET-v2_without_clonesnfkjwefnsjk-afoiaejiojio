//Falcon-180B DATASET v1.0 Category: Data structures visualization ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Node structure for linked list
typedef struct node {
    char data;
    struct node* next;
} Node;

// Stack structure using linked list
typedef struct stack {
    Node* top;
} Stack;

// Function to push an element onto the stack
void push(Stack* stack, char element) {
    Node* newNode = (Node*) malloc(sizeof(Node));
    if (newNode == NULL) {
        printf("Stack overflow\n");
        exit(0);
    }
    newNode->data = element;
    newNode->next = stack->top;
    stack->top = newNode;
}

// Function to pop an element from the stack
char pop(Stack* stack) {
    if (stack->top == NULL) {
        printf("Stack underflow\n");
        exit(0);
    }
    char element = stack->top->data;
    Node* temp = stack->top;
    stack->top = stack->top->next;
    free(temp);
    return element;
}

// Function to check if the stack is empty
int isEmpty(Stack* stack) {
    if (stack->top == NULL)
        return 1;
    else
        return 0;
}

// Function to print the stack
void printStack(Stack* stack) {
    Node* temp = stack->top;
    while (temp!= NULL) {
        printf("%c ", temp->data);
        temp = temp->next;
    }
    printf("\n");
}

int main() {
    Stack stack;
    stack.top = NULL;

    char choice;
    do {
        printf("Enter your choice:\n");
        printf("1. Push\n");
        printf("2. Pop\n");
        printf("3. Print\n");
        printf("4. Exit\n");
        scanf("%c", &choice);

        switch (choice) {
            case '1':
                char element;
                printf("Enter the element to be pushed: ");
                scanf("%c", &element);
                push(&stack, element);
                break;
            case '2':
                element = pop(&stack);
                printf("Popped element is: %c\n", element);
                break;
            case '3':
                printStack(&stack);
                break;
            case '4':
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice!\n");
        }
    } while (choice!= '4');

    return 0;
}