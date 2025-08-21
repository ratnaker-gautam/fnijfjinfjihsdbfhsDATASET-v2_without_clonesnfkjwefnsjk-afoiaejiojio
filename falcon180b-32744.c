//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 1000

typedef struct {
    int id;
    char name[50];
    int quantity;
} Item;

typedef struct {
    int top;
    int capacity;
    Item items[MAX_SIZE];
} Stack;

void init_stack(Stack *s) {
    s->top = -1;
    s->capacity = MAX_SIZE;
}

int is_empty(Stack *s) {
    return s->top == -1;
}

int is_full(Stack *s) {
    return s->top == s->capacity - 1;
}

void push(Stack *s, Item item) {
    if (is_full(s)) {
        printf("Stack is full. Cannot push item.\n");
        return;
    }
    s->top++;
    s->items[s->top] = item;
}

Item pop(Stack *s) {
    if (is_empty(s)) {
        printf("Stack is empty. Cannot pop item.\n");
        return (Item) {0};
    }
    Item item = s->items[s->top];
    s->top--;
    return item;
}

Item peek(Stack *s) {
    if (is_empty(s)) {
        printf("Stack is empty. Cannot peek item.\n");
        return (Item) {0};
    }
    return s->items[s->top];
}

void print_stack(Stack *s) {
    if (is_empty(s)) {
        printf("Stack is empty.\n");
        return;
    }
    printf("Stack:\n");
    for (int i = s->top; i >= 0; i--) {
        printf("%d: %s - %d\n", s->items[i].id, s->items[i].name, s->items[i].quantity);
    }
}

int main() {
    Stack s;
    init_stack(&s);

    Item apple = {1, "Apple", 100};
    Item orange = {2, "Orange", 200};
    Item banana = {3, "Banana", 300};

    push(&s, apple);
    push(&s, orange);
    push(&s, banana);

    print_stack(&s);

    Item popped_item = pop(&s);
    printf("Popped item: %s - %d\n", popped_item.name, popped_item.quantity);

    print_stack(&s);

    return 0;
}