//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 100

typedef struct {
    char name[MAX_SIZE];
    int quantity;
    float price;
} Item;

typedef struct {
    int top;
    Item items[MAX_SIZE];
} Stack;

void push(Stack* stack, Item item) {
    if (stack->top >= MAX_SIZE - 1) {
        printf("Stack is full. Cannot push %s\n", item.name);
        return;
    }
    stack->items[++stack->top] = item;
}

Item pop(Stack* stack) {
    if (stack->top <= 0) {
        printf("Stack is empty.\n");
        return (Item){0};
    }
    return stack->items[stack->top--];
}

void display(Stack stack) {
    printf("Stack elements are:\n");
    for (int i = stack.top; i >= 0; i--) {
        printf("%s - %d units - $%.2f\n", stack.items[i].name, stack.items[i].quantity, stack.items[i].price);
    }
}

int main() {
    Stack stack;
    stack.top = -1;

    Item apple = {"Apple", 10, 0.50};
    Item banana = {"Banana", 5, 0.25};
    Item orange = {"Orange", 8, 0.75};

    push(&stack, apple);
    push(&stack, banana);
    push(&stack, orange);

    display(stack);

    Item poppedItem = pop(&stack);
    printf("Popped item: %s\n", poppedItem.name);

    display(stack);

    return 0;
}