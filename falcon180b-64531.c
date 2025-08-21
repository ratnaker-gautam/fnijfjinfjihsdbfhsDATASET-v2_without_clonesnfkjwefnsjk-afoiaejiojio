//Falcon-180B DATASET v1.0 Category: Data structures visualization ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define structure for node in linked list
typedef struct node {
    int data;
    struct node* next;
} Node;

// Define structure for stack
typedef struct stack {
    Node* top;
} Stack;

// Function to push element onto stack
void push(Stack* stack, int data) {
    Node* newNode = (Node*) malloc(sizeof(Node));
    if(newNode == NULL) {
        printf("Stack overflow\n");
        return;
    }
    newNode->data = data;
    newNode->next = stack->top;
    stack->top = newNode;
}

// Function to pop element off stack
int pop(Stack* stack) {
    if(stack->top == NULL) {
        printf("Stack underflow\n");
        return -1;
    }
    int data = stack->top->data;
    Node* temp = stack->top;
    stack->top = stack->top->next;
    free(temp);
    return data;
}

// Function to display stack
void display(Stack* stack) {
    Node* temp = stack->top;
    printf("Stack: ");
    while(temp!= NULL) {
        printf("%d ", temp->data);
        temp = temp->next;
    }
    printf("\n");
}

int main() {
    Stack stack;
    stack.top = NULL;

    // Test push function
    push(&stack, 10);
    push(&stack, 20);
    push(&stack, 30);
    display(&stack);

    // Test pop function
    int popped = pop(&stack);
    printf("Popped: %d\n", popped);
    display(&stack);

    // Test overflow and underflow errors
    for(int i=0; i<10; i++) {
        push(&stack, i*10);
    }
    popped = pop(&stack);
    while(stack.top!= NULL) {
        popped = pop(&stack);
    }
    popped = pop(&stack); // This should print "Stack underflow"

    return 0;
}