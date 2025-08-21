//Falcon-180B DATASET v1.0 Category: User Input Sanitizer ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INPUT_SIZE 1000

typedef struct {
    int size;
    char data[MAX_INPUT_SIZE];
} InputBuffer;

void initInputBuffer(InputBuffer *buffer) {
    buffer->size = 0;
    buffer->data[0] = '\0';
}

int appendToInputBuffer(InputBuffer *buffer, const char *data) {
    int dataLength = strlen(data);
    if (buffer->size + dataLength >= MAX_INPUT_SIZE) {
        return 0;
    }
    strncat(buffer->data, data, dataLength);
    buffer->size += dataLength;
    return 1;
}

int sanitizeInput(const char *input) {
    if (input == NULL) {
        return 0;
    }
    int length = strlen(input);
    if (length == 0) {
        return 0;
    }
    for (int i = 0; i < length; i++) {
        char c = input[i];
        if (!isprint(c)) {
            return 0;
        }
    }
    return 1;
}

int main() {
    InputBuffer inputBuffer;
    initInputBuffer(&inputBuffer);

    char input[MAX_INPUT_SIZE];
    printf("Enter some input: ");
    if (fgets(input, MAX_INPUT_SIZE, stdin) == NULL) {
        printf("Error reading input!\n");
        return 1;
    }
    input[strcspn(input, "\n")] = '\0';

    if (sanitizeInput(input)) {
        if (appendToInputBuffer(&inputBuffer, input)) {
            printf("Input sanitized and added to buffer: %s\n", inputBuffer.data);
        } else {
            printf("Input buffer is full!\n");
        }
    } else {
        printf("Input contains non-printable characters!\n");
    }

    return 0;
}