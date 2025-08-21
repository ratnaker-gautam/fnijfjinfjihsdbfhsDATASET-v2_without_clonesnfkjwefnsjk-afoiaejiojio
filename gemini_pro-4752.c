//GEMINI-pro DATASET v1.0 Category: Ebook reader ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    unsigned char *data;
    size_t size;
} Buffer;

Buffer *read_file(const char *filename) {
    Buffer *buffer = malloc(sizeof(Buffer));
    if (buffer == NULL) {
        perror("malloc");
        return NULL;
    }

    FILE *file = fopen(filename, "rb");
    if (file == NULL) {
        perror("fopen");
        free(buffer);
        return NULL;
    }

    fseek(file, 0, SEEK_END);
    buffer->size = ftell(file);
    rewind(file);

    buffer->data = malloc(buffer->size);
    if (buffer->data == NULL) {
        perror("malloc");
        fclose(file);
        free(buffer);
        return NULL;
    }

    fread(buffer->data, 1, buffer->size, file);
    fclose(file);

    return buffer;
}

void free_buffer(Buffer *buffer) {
    free(buffer->data);
    free(buffer);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s FILENAME\n", argv[0]);
        return EXIT_FAILURE;
    }

    Buffer *buffer = read_file(argv[1]);
    if (buffer == NULL) {
        return EXIT_FAILURE;
    }

    printf("%s", (char *)buffer->data);

    free_buffer(buffer);

    return EXIT_SUCCESS;
}