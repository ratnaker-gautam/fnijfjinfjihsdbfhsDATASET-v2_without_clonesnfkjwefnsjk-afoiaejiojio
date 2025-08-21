//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 1000

typedef struct {
    char name[50];
    int quantity;
    float price;
} Item;

typedef struct {
    int top;
    Item stack[MAX_SIZE];
} Stack;

void push(Stack *s, Item item) {
    if (s->top == MAX_SIZE - 1) {
        printf("Stack is full. Cannot push %s\n", item.name);
        return;
    }
    s->stack[++s->top] = item;
}

Item pop(Stack *s) {
    if (s->top == -1) {
        printf("Stack is empty.\n");
        return (Item){0};
    }
    return s->stack[s->top--];
}

void display(Stack s) {
    printf("Stack elements are:\n");
    for (int i = s.top; i >= 0; i--) {
        printf("%s %d $%.2f\n", s.stack[i].name, s.stack[i].quantity, s.stack[i].price);
    }
}

int main() {
    Stack stack;
    stack.top = -1;

    Item apple = {"Apple", 10, 1.00};
    Item banana = {"Banana", 20, 0.50};
    Item orange = {"Orange", 30, 0.75};

    push(&stack, apple);
    push(&stack, banana);
    push(&stack, orange);

    display(stack);

    Item popped = pop(&stack);
    printf("Popped item: %s %d $%.2f\n", popped.name, popped.quantity, popped.price);

    return 0;
}