//MISTRAL-7B DATASET v1.0 Category: Educational ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUFFER_SIZE 10

// Circular Buffer Structure Definition
typedef struct CircularBuffer {
    int head;
    int tail;
    int count;
    char data[BUFFER_SIZE];
} CircularBuffer;

// Initialize the Circular Buffer
void init_cb(CircularBuffer *cb) {
    cb->head = 0;
    cb->tail = 0;
    cb->count = 0;
}

// Check if Circular Buffer is Full
int is_full(CircularBuffer *cb) {
    return (cb->count == BUFFER_SIZE);
}

// Check if Circular Buffer is Empty
int is_empty(CircularBuffer *cb) {
    return (cb->count == 0);
}

// Write Data to Circular Buffer
void write_cb(CircularBuffer *cb, char data) {
    if (is_full(cb)) {
        printf("Circular Buffer Overflow!\n");
        return;
    }

    cb->data[cb->tail] = data;
    cb->tail = (cb->tail + 1) % BUFFER_SIZE;
    cb->count++;
}

// Read Data from Circular Buffer
char read_cb(CircularBuffer *cb) {
    if (is_empty(cb)) {
        printf("Circular Buffer Underflow!\n");
        return '\0';
    }

    char data = cb->data[cb->head];
    cb->head = (cb->head + 1) % BUFFER_SIZE;
    cb->count--;

    return data;
}

// Test Circular Buffer Implementation
int main() {
    CircularBuffer cb;
    init_cb(&cb);

    printf("Writing Data to Circular Buffer:\n");
    for (int i = 0; i < 12; i++) {
        write_cb(&cb, i + '0');
        printf("Buffer Status: head=%d, tail=%d, count=%d\n", cb.head, cb.tail, cb.count);
    }

    printf("\nReading Data from Circular Buffer:\n");
    for (int i = 0; i < 10; i++) {
        printf("Read Data: %c\n", read_cb(&cb));
        printf("Buffer Status: head=%d, tail=%d, count=%d\n", cb.head, cb.tail, cb.count);
    }

    return 0;
}