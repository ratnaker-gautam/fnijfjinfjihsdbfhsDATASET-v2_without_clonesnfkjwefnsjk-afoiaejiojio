//Falcon-180B DATASET v1.0 Category: Antivirus scanner ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILE_SIZE 1048576 // 1 MB

typedef struct {
    char *name;
    unsigned char *data;
    size_t size;
} File;

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <file>\n", argv[0]);
        return 1;
    }

    char *filename = argv[1];
    File file = {0};

    if (file_read(&file, filename)!= 0) {
        printf("Error reading file.\n");
        return 1;
    }

    if (file.size > MAX_FILE_SIZE) {
        printf("File is too large.\n");
        return 1;
    }

    unsigned char *data = file.data;
    size_t size = file.size;

    while (size > 0) {
        if (*data == 0x4D && *(data + 1) == 0x5A) {
            printf("Possible virus found at offset %zu.\n", data - file.data);
        }
        data++;
        size--;
    }

    file_free(&file);
    return 0;
}

int file_read(File *file, char *filename) {
    FILE *fp = fopen(filename, "rb");
    if (fp == NULL) {
        return -1;
    }

    fseek(fp, 0, SEEK_END);
    file->size = ftell(fp);
    rewind(fp);

    if (file->size == 0) {
        return -1;
    }

    file->data = malloc(file->size);
    if (file->data == NULL) {
        return -1;
    }

    size_t bytes_read = fread(file->data, 1, file->size, fp);
    if (bytes_read!= file->size) {
        return -1;
    }

    fclose(fp);
    return 0;
}

void file_free(File *file) {
    free(file->data);
    memset(file, 0, sizeof(*file));
}