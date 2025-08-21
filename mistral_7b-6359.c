//MISTRAL-7B DATASET v1.0 Category: Palindrome Checker ; Style: minimalist
#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include <stdlib.h>

#define BUF_SIZE 101

typedef struct {
    int head;
    int tail;
    char buffer[BUF_SIZE];
} ring_buffer;

void rb_init(ring_buffer *rb) {
    rb->head = 0;
    rb->tail = 0;
}

bool rb_is_full(ring_buffer *rb) {
    return ((rb->tail + 1) % BUF_SIZE == rb->head);
}

void rb_push(ring_buffer *rb, char c) {
    if (rb_is_full(rb)) {
        fprintf(stderr, "Circular buffer is full.\n");
        exit(EXIT_FAILURE);
    }

    rb->buffer[rb->tail] = c;
    rb->tail = (rb->tail + 1) % BUF_SIZE;
}

bool is_palindrome(const char *str) {
    ring_buffer rb;
    rb_init(&rb);

    for (size_t i = 0; str[i]; i++) {
        rb_push(&rb, str[i]);
    }

    size_t start = rb.head;
    size_t end = rb.tail;

    do {
        if (rb.buffer[start] != rb.buffer[end]) {
            return false;
        }
        start = (start + 1) % BUF_SIZE;
        end = (end + 1) % BUF_SIZE;
    } while (start != rb.tail);

    return true;
}

int main() {
    char str[101];

    printf("Enter a string: ");
    fgets(str, sizeof(str), stdin);

    if (str[0] == '\n') {
        printf("Invalid input.\n");
        return EXIT_FAILURE;
    }

    str[strcspn(str, "\n")] = '\0';

    if (is_palindrome(str)) {
        printf("The string is a palindrome.\n");
    } else {
        printf("The string is not a palindrome.\n");
    }

    return EXIT_SUCCESS;
}