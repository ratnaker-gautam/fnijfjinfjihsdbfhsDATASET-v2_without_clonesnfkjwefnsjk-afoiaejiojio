//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 1000

typedef struct {
    char name[50];
    int quantity;
    int price;
} Item;

typedef struct {
    int top;
    int capacity;
    Item items[MAX_SIZE];
} Stack;

void push(Stack* stack, Item item) {
    if (stack->top == stack->capacity) {
        printf("Stack overflow! Cannot push %s.\n", item.name);
        return;
    }
    stack->items[++stack->top] = item;
    printf("Pushed %s to the stack.\n", item.name);
}

Item pop(Stack* stack) {
    if (stack->top == -1) {
        printf("Stack underflow! Cannot pop.\n");
        return (Item){ 0 };
    }
    Item item = stack->items[stack->top--];
    printf("Popped %s from the stack.\n", item.name);
    return item;
}

Item peek(Stack* stack) {
    if (stack->top == -1) {
        printf("Stack is empty! Cannot peek.\n");
        return (Item){ 0 };
    }
    return stack->items[stack->top];
}

int is_empty(Stack* stack) {
    return stack->top == -1;
}

int is_full(Stack* stack) {
    return stack->top == stack->capacity - 1;
}

void display(Stack* stack) {
    if (is_empty(stack)) {
        printf("Stack is empty.\n");
        return;
    }
    printf("Stack contents:\n");
    for (int i = stack->top; i >= 0; i--) {
        printf("%s - %d units - $%d\n", stack->items[i].name, stack->items[i].quantity, stack->items[i].price);
    }
}

int main() {
    Stack warehouse;
    warehouse.top = -1;
    warehouse.capacity = MAX_SIZE;

    Item apple = { "Apple", 100, 1 };
    Item orange = { "Orange", 200, 2 };
    Item banana = { "Banana", 300, 3 };

    push(&warehouse, apple);
    push(&warehouse, orange);
    push(&warehouse, banana);

    display(&warehouse);

    Item popped_item = pop(&warehouse);
    printf("Popped item: %s\n", popped_item.name);

    display(&warehouse);

    return 0;
}