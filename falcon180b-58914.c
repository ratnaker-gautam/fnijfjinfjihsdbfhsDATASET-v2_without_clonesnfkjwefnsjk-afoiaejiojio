//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 100
#define MAX_PRODUCTS 50

typedef struct {
    char name[50];
    int quantity;
    float price;
} Product;

typedef struct {
    int top;
    Product stack[MAX_SIZE];
} Stack;

void init(Stack *s) {
    s->top = -1;
}

int is_empty(Stack *s) {
    return s->top == -1;
}

int is_full(Stack *s) {
    return s->top == MAX_SIZE - 1;
}

void push(Stack *s, Product p) {
    if (is_full(s)) {
        printf("Stack overflow!\n");
        return;
    }
    s->top++;
    s->stack[s->top] = p;
}

Product pop(Stack *s) {
    if (is_empty(s)) {
        printf("Stack underflow!\n");
        exit(1);
    }
    Product p = s->stack[s->top];
    s->top--;
    return p;
}

void print_stack(Stack *s) {
    if (is_empty(s)) {
        printf("Stack is empty.\n");
        return;
    }
    printf("Stack elements:\n");
    for (int i = s->top; i >= 0; i--) {
        printf("%d. %s: %d units, $%.2f each\n", i+1, s->stack[i].name, s->stack[i].quantity, s->stack[i].price);
    }
}

void main() {
    Stack s;
    init(&s);

    int choice;
    do {
        printf("\nWarehouse Management System\n");
        printf("1. Add product\n2. Remove product\n3. View products\n4. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter product name: ");
                scanf("%s", s.stack[s.top].name);
                printf("Enter product quantity: ");
                scanf("%d", &s.stack[s.top].quantity);
                printf("Enter product price: $");
                scanf("%f", &s.stack[s.top].price);
                push(&s, s.stack[s.top]);
                break;
            case 2:
                Product p = pop(&s);
                printf("Removed product: %s\n", p.name);
                break;
            case 3:
                print_stack(&s);
                break;
            case 4:
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice!\n");
        }

    } while (choice!= 4);
}