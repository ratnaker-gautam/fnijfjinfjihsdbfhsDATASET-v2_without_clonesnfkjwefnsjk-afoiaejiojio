//Falcon-180B DATASET v1.0 Category: Data structures visualization ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum size of the stack
#define MAX_SIZE 100

// Define a structure for the stack
typedef struct {
    char data[MAX_SIZE]; // The data in the stack
    int top; // The top element in the stack
} Stack;

// Initialize the stack
void init(Stack* s) {
    s->top = -1; // Start at -1 because the stack is empty
}

// Push an element onto the stack
void push(Stack* s, char c) {
    if (s->top == MAX_SIZE - 1) {
        printf("Stack overflow! ");
        return;
    }
    s->data[++s->top] = c;
}

// Pop an element off the stack
char pop(Stack* s) {
    if (s->top == -1) {
        printf("Stack underflow! ");
        return 0;
    }
    return s->data[s->top--];
}

// Display the contents of the stack
void display(Stack* s) {
    if (s->top == -1) {
        printf("Stack is empty! ");
        return;
    }
    printf("Stack: ");
    for (int i = s->top; i >= 0; i--) {
        printf("%c ", s->data[i]);
    }
    printf("\n");
}

// Main function
int main() {
    Stack s;
    init(&s);
    push(&s, 'a');
    push(&s, 'b');
    push(&s, 'c');
    display(&s);
    char c = pop(&s);
    printf("Popped element: %c\n", c);
    display(&s);
    return 0;
}