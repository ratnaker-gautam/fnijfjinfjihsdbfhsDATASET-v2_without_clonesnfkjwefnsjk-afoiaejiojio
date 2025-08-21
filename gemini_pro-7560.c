//GEMINI-pro DATASET v1.0 Category: Building a CSV Reader ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char *buffer;
    size_t size;
    size_t capacity;
} CSVBuffer;

CSVBuffer *csvbuffer_new() {
    CSVBuffer *buffer = malloc(sizeof(CSVBuffer));
    if (buffer == NULL) {
        return NULL;
    }
    buffer->buffer = NULL;
    buffer->size = 0;
    buffer->capacity = 0;
    return buffer;
}

void csvbuffer_free(CSVBuffer *buffer) {
    if (buffer == NULL) {
        return;
    }
    free(buffer->buffer);
    free(buffer);
}

int csvbuffer_append(CSVBuffer *buffer, const char *str, size_t len) {
    if (buffer == NULL || str == NULL) {
        return -1;
    }
    if (buffer->size + len + 1 > buffer->capacity) {
        size_t new_capacity = buffer->capacity * 2;
        if (new_capacity == 0) {
            new_capacity = 1024;
        }
        char *new_buffer = realloc(buffer->buffer, new_capacity);
        if (new_buffer == NULL) {
            return -1;
        }
        buffer->buffer = new_buffer;
        buffer->capacity = new_capacity;
    }
    memcpy(buffer->buffer + buffer->size, str, len);
    buffer->size += len;
    buffer->buffer[buffer->size] = '\0';
    return 0;
}

int csvbuffer_read_line(CSVBuffer *buffer, char **line) {
    if (buffer == NULL || line == NULL) {
        return -1;
    }
    *line = NULL;
    size_t i = 0;
    while (i < buffer->size && buffer->buffer[i] != '\n') {
        i++;
    }
    if (i == buffer->size) {
        return 0;
    }
    *line = buffer->buffer;
    buffer->buffer += i + 1;
    buffer->size -= i + 1;
    return 1;
}

int main(void) {
    CSVBuffer *buffer = csvbuffer_new();
    if (buffer == NULL) {
        fprintf(stderr, "Failed to create CSV buffer\n");
        return EXIT_FAILURE;
    }

    FILE *fp = fopen("data.csv", "r");
    if (fp == NULL) {
        fprintf(stderr, "Failed to open CSV file\n");
        csvbuffer_free(buffer);
        return EXIT_FAILURE;
    }

    char *line;
    while (csvbuffer_read_line(buffer, &line)) {
        printf("%s\n", line);
    }

    fclose(fp);
    csvbuffer_free(buffer);

    return EXIT_SUCCESS;
}