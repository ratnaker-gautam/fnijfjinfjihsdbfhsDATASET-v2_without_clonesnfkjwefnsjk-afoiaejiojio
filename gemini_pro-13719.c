//GEMINI-pro DATASET v1.0 Category: Data recovery tool ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

typedef struct {
    uint8_t* data;
    size_t size;
} File;

File* open_file(const char* filename) {
    FILE* fp = fopen(filename, "rb");
    if (fp == NULL) {
        return NULL;
    }

    fseek(fp, 0, SEEK_END);
    size_t size = ftell(fp);
    fseek(fp, 0, SEEK_SET);

    uint8_t* data = malloc(size);
    if (data == NULL) {
        fclose(fp);
        return NULL;
    }

    size_t bytes_read = fread(data, 1, size, fp);
    if (bytes_read != size) {
        fclose(fp);
        free(data);
        return NULL;
    }

    fclose(fp);

    File* file = malloc(sizeof(File));
    if (file == NULL) {
        free(data);
        return NULL;
    }

    file->data = data;
    file->size = size;

    return file;
}

void close_file(File* file) {
    free(file->data);
    free(file);
}

int main(int argc, char** argv) {
    if (argc != 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    File* file = open_file(argv[1]);
    if (file == NULL) {
        printf("Error opening file %s\n", argv[1]);
        return EXIT_FAILURE;
    }

    // Do something with the file's data...

    close_file(file);

    return EXIT_SUCCESS;
}