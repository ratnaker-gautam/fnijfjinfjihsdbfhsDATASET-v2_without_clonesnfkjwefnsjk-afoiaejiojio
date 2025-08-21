//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: thoughtful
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
    int capacity;
    Item items[MAX_SIZE];
} Stack;

void push(Stack *stack, Item item) {
    if (stack->top == stack->capacity - 1) {
        printf("Stack is full. Cannot push %s.\n", item.name);
        return;
    }
    stack->items[++stack->top] = item;
}

Item pop(Stack *stack) {
    if (stack->top == -1) {
        printf("Stack is empty.\n");
        exit(0);
    }
    return stack->items[stack->top--];
}

void display(Stack stack) {
    printf("Stack:\n");
    for (int i = stack.top; i >= 0; i--) {
        printf("%-20s %d $%.2f\n", stack.items[i].name, stack.items[i].quantity, stack.items[i].price);
    }
}

int main() {
    Stack stack;
    stack.top = -1;
    stack.capacity = MAX_SIZE;

    Item item1 = {"Apple", 10, 0.50};
    Item item2 = {"Banana", 5, 0.25};
    Item item3 = {"Orange", 20, 0.75};

    push(&stack, item1);
    push(&stack, item2);
    push(&stack, item3);

    display(stack);

    Item poppedItem = pop(&stack);
    printf("Popped item: %s\n", poppedItem.name);

    display(stack);

    return 0;
}