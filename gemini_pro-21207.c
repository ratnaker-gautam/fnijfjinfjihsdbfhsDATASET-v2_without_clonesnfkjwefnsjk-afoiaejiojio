//GEMINI-pro DATASET v1.0 Category: Queue Implementation ; Style: mathematical
#include <stdio.h>

#if !defined(QUEUE_SIZE)
#define QUEUE_SIZE 10
#endif /* QUEUE_SIZE */

typedef struct Stack {
    int arr[QUEUE_SIZE];
    int capacity;
    int top;
} Stack;

void push(Stack *s, int data) {
    if (s->top == s->capacity) {
        printf("Stack Overflow! Cannot push %d\n", data);
        return;
    }

    s->arr[s->top++] = data;
}

int pop(Stack *s) {
    if (s->top == 0) {
        printf("Stack Underflow! Cannot pop\n");
        return -1;
    }

    return s->arr[--s->top];
}

int main() {
    Stack s1;
    s1.top = 0;
    s1.capacity = QUEUE_SIZE;

    // Push some elements into the stack
    push(&s1, 1);
    push(&s1, 2);
    push(&s1, 3);
    push(&s1, 4);
    push(&s1, 5);

    // Print the stack
    printf("Stack: ");
    for (int i = 0; i < s1.top; i++) {
        printf("%d ", s1.arr[i]);
    }
    printf("\n");

    // Pop some elements from the stack
    int popped_element = pop(&s1);
    printf("Popped element: %d\n", popped_element);
    popped_element = pop(&s1);
    printf("Popped element: %d\n", popped_element);

    // Print the stack
    printf("Stack: ");
    for (int i = 0; i < s1.top; i++) {
        printf("%d ", s1.arr[i]);
    }
    printf("\n");

    return 0;
}