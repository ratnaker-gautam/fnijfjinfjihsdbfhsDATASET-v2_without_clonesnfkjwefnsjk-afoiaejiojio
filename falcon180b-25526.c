//Falcon-180B DATASET v1.0 Category: Data structures visualization ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// Define the node structure
typedef struct node {
    int data;
    struct node* next;
} Node;

// Define the stack structure
typedef struct stack {
    Node* top;
} Stack;

// Create a new node with the given data
Node* createNode(int data) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    if (newNode == NULL) {
        printf("Error: Memory allocation failed\n");
        exit(1);
    }
    newNode->data = data;
    newNode->next = NULL;
    return newNode;
}

// Create a new stack
Stack* createStack() {
    Stack* newStack = (Stack*)malloc(sizeof(Stack));
    if (newStack == NULL) {
        printf("Error: Memory allocation failed\n");
        exit(1);
    }
    newStack->top = NULL;
    return newStack;
}

// Push a node onto the stack
void push(Stack* stack, int data) {
    Node* newNode = createNode(data);
    newNode->next = stack->top;
    stack->top = newNode;
}

// Pop a node off the stack
Node* pop(Stack* stack) {
    if (stack->top == NULL) {
        printf("Error: Stack is empty\n");
        exit(1);
    }
    Node* tempNode = stack->top;
    stack->top = stack->top->next;
    free(tempNode);
    return tempNode;
}

// Print the stack
void printStack(Stack* stack) {
    Node* currentNode = stack->top;
    while (currentNode!= NULL) {
        printf("%d ", currentNode->data);
        currentNode = currentNode->next;
    }
    printf("\n");
}

int main() {
    Stack* myStack = createStack();
    int choice;
    do {
        printf("Enter your choice:\n");
        printf("1. Push\n");
        printf("2. Pop\n");
        printf("3. Print stack\n");
        printf("4. Exit\n");
        scanf("%d", &choice);
        switch (choice) {
        case 1:
            int data;
            printf("Enter data to push: ");
            scanf("%d", &data);
            push(myStack, data);
            break;
        case 2:
            Node* poppedNode = pop(myStack);
            printf("Popped element: %d\n", poppedNode->data);
            free(poppedNode);
            break;
        case 3:
            printStack(myStack);
            break;
        case 4:
            exit(0);
        default:
            printf("Invalid choice\n");
        }
    } while (choice!= 4);
    return 0;
}