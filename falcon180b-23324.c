//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 100

typedef struct {
    char name[20];
    int quantity;
    float price;
} Item;

typedef struct {
    int top;
    Item stack[MAX_SIZE];
} Stack;

void push(Stack* s, Item item) {
    if (s->top == MAX_SIZE - 1) {
        printf("Stack is full. Cannot push %s.\n", item.name);
        return;
    }
    s->stack[++s->top] = item;
}

Item pop(Stack* s) {
    if (s->top == -1) {
        printf("Stack is empty.\n");
        return (Item){.name = "",.quantity = 0,.price = 0 };
    }
    return s->stack[s->top--];
}

void display(Stack s) {
    printf("Stack elements are:\n");
    for (int i = s.top; i >= 0; i--) {
        printf("%s - %d units - $%.2f\n", s.stack[i].name, s.stack[i].quantity, s.stack[i].price);
    }
}

int main() {
    Stack warehouse;
    warehouse.top = -1;

    push(&warehouse, (Item){.name = "Apples",.quantity = 50,.price = 1.00 });
    push(&warehouse, (Item){.name = "Oranges",.quantity = 25,.price = 2.50 });
    push(&warehouse, (Item){.name = "Bananas",.quantity = 75,.price = 0.50 });

    display(warehouse);

    Item removedItem = pop(&warehouse);
    printf("Removed item: %s\n", removedItem.name);

    display(warehouse);

    return 0;
}