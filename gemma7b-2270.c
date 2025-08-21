//Gemma-7B DATASET v1.0 Category: Cat Language Translator ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

typedef struct {
    char *buffer;
    int size;
    int capacity;
} Buffer;

void buffer_init(Buffer *buffer, int capacity) {
    buffer->buffer = malloc(capacity * sizeof(char));
    buffer->size = 0;
    buffer->capacity = capacity;
}

void buffer_append(Buffer *buffer, char data) {
    if (buffer->size == buffer->capacity) {
        buffer_double(buffer);
    }
    buffer->buffer[buffer->size++] = data;
}

void buffer_double(Buffer *buffer) {
    buffer->capacity *= 2;
    buffer->buffer = realloc(buffer->buffer, buffer->capacity * sizeof(char));
}

int main() {
    Buffer *buffer = NULL;
    buffer_init(buffer, MAX_BUFFER_SIZE);

    char input[MAX_BUFFER_SIZE];
    printf("Enter C Cat Language (CCL): ");
    fgets(input, MAX_BUFFER_SIZE, stdin);

    for (int i = 0; input[i] != '\0'; i++) {
        buffer_append(buffer, input[i]);
    }

    char translated[MAX_BUFFER_SIZE];
    translated[0] = '\0';

    for (int i = 0; buffer->buffer[i] != '\0'; i++) {
        switch (buffer->buffer[i]) {
            case 'a':
                translated[i] = 'A';
                break;
            case 'e':
                translated[i] = 'E';
                break;
            case 'i':
                translated[i] = 'I';
                break;
            case 'o':
                translated[i] = 'O';
                break;
            case 'u':
                translated[i] = 'U';
                break;
            default:
                translated[i] = buffer->buffer[i];
                break;
        }
    }

    printf("Translated CCL: ");
    printf("%s", translated);

    return 0;
}