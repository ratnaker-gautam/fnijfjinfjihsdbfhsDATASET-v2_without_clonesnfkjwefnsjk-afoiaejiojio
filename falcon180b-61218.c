//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: active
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

void init_stack(Stack* s) {
    s->top = -1;
    s->capacity = MAX_SIZE;
}

int is_empty(Stack* s) {
    return s->top == -1;
}

int is_full(Stack* s) {
    return s->top == s->capacity - 1;
}

void push(Stack* s, Item item) {
    if (is_full(s)) {
        printf("Stack is full. Cannot push %s.\n", item.name);
        return;
    }
    s->top++;
    s->items[s->top] = item;
}

Item pop(Stack* s) {
    if (is_empty(s)) {
        printf("Stack is empty. Cannot pop.\n");
        return (Item){ 0 };
    }
    Item item = s->items[s->top];
    s->top--;
    return item;
}

void print_stack(Stack* s) {
    if (is_empty(s)) {
        printf("Stack is empty.\n");
        return;
    }
    printf("Stack:\n");
    for (int i = s->top; i >= 0; i--) {
        printf("%s - %d units - $%.2f\n", s->items[i].name, s->items[i].quantity, s->items[i].price);
    }
}

int main() {
    Stack stack;
    init_stack(&stack);

    push(&stack, (Item){ "Apples", 10, 1.50 });
    push(&stack, (Item){ "Oranges", 20, 2.00 });
    push(&stack, (Item){ "Bananas", 30, 1.00 });

    print_stack(&stack);

    Item popped_item = pop(&stack);
    printf("Popped item: %s - %d units - $%.2f\n", popped_item.name, popped_item.quantity, popped_item.price);

    print_stack(&stack);

    return 0;
}