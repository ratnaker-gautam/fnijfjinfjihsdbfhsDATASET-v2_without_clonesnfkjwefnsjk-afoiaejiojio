//MISTRAL-7B DATASET v1.0 Category: Educational ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100

typedef struct {
    int key;
    int value;
} Element;

Element elements[MAX_SIZE];
int top = 0;

void push(Element e) {
    elements[top++] = e;
}

Element pop() {
    if (top <= 0) {
        printf("Stack underflow!\n");
        exit(EXIT_FAILURE);
    }
    return elements[--top];
}

void print_stack() {
    int i;
    for (i = 0; i < top; i++) {
        printf("(%d, %d)\n", elements[i].key, elements[i].value);
    }
}

int main() {
    srand(time(NULL));
    int i;
    for (i = 0; i < MAX_SIZE / 2; i++) {
        Element e;
        e.key = rand() % MAX_SIZE;
        e.value = rand() % 100;
        push(e);
    }

    printf("Stack after pushing %d elements:\n", MAX_SIZE / 2);
    print_stack();

    for (i = 0; i < MAX_SIZE / 2; i++) {
        Element e = pop();
        printf("Popped (%d, %d)\n", e.key, e.value);
    }

    printf("Stack after popping %d elements:\n", MAX_SIZE / 2);
    print_stack();

    return EXIT_SUCCESS;
}