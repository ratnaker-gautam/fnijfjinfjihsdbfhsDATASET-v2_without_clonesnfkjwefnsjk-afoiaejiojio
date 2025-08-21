//Falcon-180B DATASET v1.0 Category: Educational ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 1000

struct Stack {
    char *data[MAX_SIZE];
    int top;
};

void init(struct Stack *s) {
    s->top = -1;
}

int is_empty(struct Stack *s) {
    return s->top == -1;
}

int is_full(struct Stack *s) {
    return s->top == MAX_SIZE - 1;
}

void push(struct Stack *s, char *str) {
    if (is_full(s)) {
        printf("Stack overflow\n");
        return;
    }
    s->data[++s->top] = strdup(str);
}

char* pop(struct Stack *s) {
    if (is_empty(s)) {
        printf("Stack underflow\n");
        return NULL;
    }
    char *str = s->data[s->top--];
    free(str);
    return str;
}

void print(struct Stack *s) {
    if (is_empty(s)) {
        printf("Stack is empty\n");
        return;
    }
    printf("Stack elements:\n");
    for (int i = s->top; i >= 0; i--) {
        printf("%s\n", s->data[i]);
    }
}

int main() {
    struct Stack s;
    init(&s);
    push(&s, "Hello");
    push(&s, "World");
    push(&s, "Ken");
    push(&s, "Thompson");
    print(&s);
    char *str = pop(&s);
    printf("Popped element: %s\n", str);
    print(&s);
    str = pop(&s);
    printf("Popped element: %s\n", str);
    print(&s);
    str = pop(&s);
    printf("Popped element: %s\n", str);
    print(&s);
    str = pop(&s);
    printf("Popped element: %s\n", str);
    print(&s);
    str = pop(&s);
    printf("Popped element: %s\n", str);
    return 0;
}