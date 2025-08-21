//GPT-4o-mini DATASET v1.0 Category: Data structures visualization ; Style: surprised
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 100

typedef struct {
    int data[MAX_SIZE];
    int top;
} Stack;

typedef struct {
    int data[MAX_SIZE];
    int front, rear;
} Queue;

void initStack(Stack *s) {
    s->top = -1;
}

int isFullStack(Stack *s) {
    return s->top == MAX_SIZE - 1;
}

int isEmptyStack(Stack *s) {
    return s->top == -1;
}

void push(Stack *s, int value) {
    if (isFullStack(s)) {
        printf("Oops! Stack overflow! Can't push %d\n", value);
    } else {
        s->data[++(s->top)] = value;
        printf("Wow! Pushed %d onto the stack.\n", value);
    }
}

int pop(Stack *s) {
    if (isEmptyStack(s)) {
        printf("Oh no! Stack underflow! Can't pop from an empty stack.\n");
        return -1;
    } else {
        printf("Yay! Popped %d from the stack.\n", s->data[(s->top)--]);
        return s->data[s->top + 1];
    }
}

void initQueue(Queue *q) {
    q->front = -1;
    q->rear = -1;
}

int isFullQueue(Queue *q) {
    return (q->rear + 1) % MAX_SIZE == q->front;
}

int isEmptyQueue(Queue *q) {
    return q->front == -1;
}

void enqueue(Queue *q, int value) {
    if (isFullQueue(q)) {
        printf("Oh snap! Queue overflow! Can't enqueue %d\n", value);
    } else {
        if (isEmptyQueue(q)) {
            q->front = 0;
        }
        q->rear = (q->rear + 1) % MAX_SIZE;
        q->data[q->rear] = value;
        printf("Awesome! Enqueued %d to the queue.\n", value);
    }
}

int dequeue(Queue *q) {
    if (isEmptyQueue(q)) {
        printf("Oops! Queue underflow! Can't dequeue from an empty queue.\n");
        return -1;
    } else {
        int removedValue = q->data[q->front];
        printf("Superb! Dequeued %d from the queue.\n", removedValue);
        if (q->front == q->rear) {
            q->front = q->rear = -1; // Queue is now empty
        } else {
            q->front = (q->front + 1) % MAX_SIZE;
        }
        return removedValue;
    }
}

void displayStack(Stack *s) {
    if (isEmptyStack(s)) {
        printf("The stack is empty! What a bummer!\n");
    } else {
        printf("Current Stack (top to bottom): ");
        for (int i = s->top; i >= 0; i--) {
            printf("%d ", s->data[i]);
        }
        printf("\n");
    }
}

void displayQueue(Queue *q) {
    if (isEmptyQueue(q)) {
        printf("The queue is empty! What a drag!\n");
    } else {
        printf("Current Queue (front to rear): ");
        for (int i = q->front; i != q->rear; i = (i + 1) % MAX_SIZE) {
            printf("%d ", q->data[i]);
        }
        printf("%d ", q->data[q->rear]);
        printf("\n");
    }
}

int main() {
    printf("Surprise! Let's play with stacks and queues!\n");

    Stack stack;
    Queue queue;
    initStack(&stack);
    initQueue(&queue);

    printf("\nLet's start pushing some numbers to the stack...\n");
    for (int i = 0; i < 5; i++) {
        push(&stack, i * 10);
        displayStack(&stack);
    }

    printf("\nNow, let's pop some numbers from the stack!\n");
    for (int i = 0; i < 3; i++) {
        pop(&stack);
        displayStack(&stack);
    }

    printf("\nLet's start enqueuing some numbers to the queue...\n");
    for (int i = 0; i < 5; i++) {
        enqueue(&queue, i * 20);
        displayQueue(&queue);
    }

    printf("\nNow, let's dequeue some numbers from the queue!\n");
    for (int i = 0; i < 3; i++) {
        dequeue(&queue);
        displayQueue(&queue);
    }

    printf("\nWow! We just played with stacks and queues! What a ride!\n");
    
    return 0;
}