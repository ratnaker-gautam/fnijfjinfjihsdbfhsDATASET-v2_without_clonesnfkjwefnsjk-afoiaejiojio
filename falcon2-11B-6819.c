//Falcon2-11B DATASET v1.0 Category: Memory Game ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#define MAX_SIZE 10

typedef struct node {
    int value;
    struct node* next;
} Node;

typedef struct {
    int top;
    Node* stack[MAX_SIZE];
} Stack;

Stack create_stack() {
    Stack stack = {0, (Node*)malloc(sizeof(Node)*MAX_SIZE)};
    for(int i = 0; i < MAX_SIZE; i++) {
        stack.stack[i] = NULL;
    }
    return stack;
}

void push(Stack* stack, int value) {
    if(stack->top >= MAX_SIZE) {
        fprintf(stderr, "Stack is full.\n");
        exit(1);
    }
    Node* new_node = (Node*)malloc(sizeof(Node));
    new_node->value = value;
    new_node->next = stack->stack[stack->top];
    stack->stack[stack->top] = new_node;
    stack->top++;
}

int pop(Stack* stack) {
    if(stack->top == 0) {
        fprintf(stderr, "Stack is empty.\n");
        exit(1);
    }
    int value = stack->stack[stack->top-1]->value;
    Node* node = stack->stack[stack->top-1];
    stack->stack[stack->top-1] = stack->stack[stack->top];
    stack->top--;
    free(node);
    return value;
}

int main() {
    Stack stack = create_stack();
    int value1, value2, value3, value4, value5, value6, value7, value8, value9, value10;
    
    printf("Enter 10 values (0 to 9): ");
    for(int i = 0; i < 10; i++) {
        scanf("%d", &value1);
        push(&stack, value1);
    }
    
    Node* node = stack.stack[0];
    int top = stack.top - 1;
    
    while(top > 0) {
        Node* temp = node->next;
        if(temp == NULL) {
            printf("Game Over!\n");
            break;
        }
        node = temp;
        top--;
    }
    
    while(node!= NULL) {
        if(node->value == value1) {
            Node* temp = node->next;
            if(temp == NULL) {
                printf("Match!\n");
                break;
            }
            node = temp;
        } else {
            node = node->next;
        }
    }
    
    for(int i = 0; i < 10; i++) {
        scanf("%d", &value2);
        pop(&stack);
        if(value2!= value1) {
            printf("Game Over!\n");
            break;
        }
    }
    
    while(stack.top > 0) {
        Node* temp = stack.stack[stack.top-1];
        stack.stack[stack.top-1] = NULL;
        stack.top--;
        free(temp);
    }
    
    return 0;
}