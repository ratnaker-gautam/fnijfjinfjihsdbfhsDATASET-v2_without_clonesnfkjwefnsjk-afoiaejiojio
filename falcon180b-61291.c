//Falcon-180B DATASET v1.0 Category: User Input Sanitizer ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_BUFFER_SIZE 1024

typedef struct input_buffer {
    char buffer[MAX_BUFFER_SIZE];
    int buffer_index;
} input_buffer_t;

void init_buffer(input_buffer_t* buffer) {
    buffer->buffer_index = 0;
    memset(buffer->buffer, 0, MAX_BUFFER_SIZE);
}

int add_char(input_buffer_t* buffer, char c) {
    if (buffer->buffer_index >= MAX_BUFFER_SIZE) {
        printf("Error: Input buffer overflow\n");
        exit(1);
    }

    buffer->buffer[buffer->buffer_index++] = c;
    return 0;
}

int remove_char(input_buffer_t* buffer) {
    if (buffer->buffer_index == 0) {
        printf("Error: Input buffer underflow\n");
        exit(1);
    }

    buffer->buffer_index--;
    return 0;
}

int get_buffer_size(input_buffer_t* buffer) {
    return buffer->buffer_index;
}

int get_buffer_string(input_buffer_t* buffer, char* str) {
    if (buffer->buffer_index == 0) {
        printf("Error: Input buffer is empty\n");
        exit(1);
    }

    strncpy(str, buffer->buffer, buffer->buffer_index);
    str[buffer->buffer_index] = '\0';
    return 0;
}

int main() {
    input_buffer_t input_buffer;

    init_buffer(&input_buffer);

    char c;
    while ((c = getchar())!= EOF) {
        if (isprint(c)) {
            add_char(&input_buffer, c);
        } else {
            printf("Error: Invalid character\n");
        }
    }

    char input[MAX_BUFFER_SIZE];
    get_buffer_string(&input_buffer, input);

    printf("Sanitized input: %s\n", input);

    return 0;
}