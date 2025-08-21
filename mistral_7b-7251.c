//MISTRAL-7B DATASET v1.0 Category: Warehouse Management System ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define ITEM_SIZE 50

typedef struct {
    char name[ITEM_SIZE];
    int stock;
} Item;

typedef struct {
    Item items[MAX_ITEMS];
    int top;
} Stack;

void init_stack(Stack *stack) {
    stack->top = -1;
}

int is_empty(Stack *stack) {
    return stack->top == -1;
}

void push(Stack *stack, Item item) {
    if (stack->top == MAX_ITEMS - 1) {
        printf("Stack Overflow!\n");
        return;
    }
    stack->items[++stack->top] = item;
}

Item pop(Stack *stack) {
    if (is_empty(stack)) {
        printf("Stack Underflow!\n");
        exit(EXIT_FAILURE);
    }
    return stack->items[stack->top--];
}

void display_item(Item item) {
    printf("%s: %d\n", item.name, item.stock);
}

void add_item(char *name, int stock, Stack *stack) {
    Item new_item = {name, stock};
    push(stack, new_item);
}

void print_stack(Stack *stack) {
    if (is_empty(stack)) {
        printf("Stack is empty.\n");
        return;
    }
    printf("Stack contents:\n");
    for (int i = stack->top; i >= 0; i--) {
        display_item(stack->items[i]);
    }
}

int main() {
    Stack inventory;
    init_stack(&inventory);

    add_item("Apple", 20, &inventory);
    add_item("Banana", 30, &inventory);
    add_item("Orange", 15, &inventory);

    printf("Initial inventory:\n");
    print_stack(&inventory);

    Item apple = pop(&inventory);
    printf("Removed Apple: %s, %d\n", apple.name, apple.stock);

    Item orange = {.name = "Mandarin", .stock = 5};
    add_item("Orange", 5, &inventory);

    printf("Updated inventory:\n");
    print_stack(&inventory);

    return EXIT_SUCCESS;
}