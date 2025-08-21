//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 1000
#define MAX_ITEMS 100

struct item {
    char name[MAX_SIZE];
    int quantity;
};

struct stack {
    struct item items[MAX_ITEMS];
    int top;
};

void init_stack(struct stack* s) {
    s->top = -1;
}

int is_empty(struct stack* s) {
    return s->top == -1;
}

int is_full(struct stack* s) {
    return s->top == MAX_ITEMS - 1;
}

void push(struct stack* s, struct item i) {
    if (is_full(s)) {
        printf("Stack is full!\n");
        return;
    }
    s->items[++s->top] = i;
}

struct item pop(struct stack* s) {
    if (is_empty(s)) {
        printf("Stack is empty!\n");
        return (struct item){ 0 };
    }
    return s->items[s->top--];
}

void print_stack(struct stack* s) {
    if (is_empty(s)) {
        printf("Stack is empty!\n");
        return;
    }
    printf("Stack:\n");
    for (int i = s->top; i >= 0; i--) {
        printf("[%d] %s %d\n", i, s->items[i].name, s->items[i].quantity);
    }
}

int main() {
    struct stack s;
    init_stack(&s);

    push(&s, (struct item){ "Apples", 10 });
    push(&s, (struct item){ "Oranges", 5 });
    push(&s, (struct item){ "Bananas", 15 });

    print_stack(&s);

    struct item popped = pop(&s);
    printf("Popped: %s %d\n", popped.name, popped.quantity);

    print_stack(&s);

    return 0;
}