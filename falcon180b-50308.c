//Falcon-180B DATASET v1.0 Category: Antivirus scanner ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILE_SIZE (1024 * 1024) // 1 MB

typedef struct {
    char *name;
    int size;
    unsigned char *data;
} File;

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <file>\n", argv[0]);
        return 1;
    }

    char *filename = argv[1];
    FILE *file = fopen(filename, "rb");

    if (file == NULL) {
        printf("Error opening file: %s\n", filename);
        return 1;
    }

    fseek(file, 0, SEEK_END);
    long filesize = ftell(file);

    if (filesize > MAX_FILE_SIZE) {
        printf("File is too large: %s\n", filename);
        fclose(file);
        return 1;
    }

    rewind(file);

    File *f = malloc(sizeof(File));
    if (f == NULL) {
        printf("Memory error\n");
        fclose(file);
        return 1;
    }

    f->name = strdup(filename);
    f->size = filesize;
    f->data = malloc(filesize);

    if (f->name == NULL || f->data == NULL) {
        printf("Memory error\n");
        free(f->name);
        free(f->data);
        free(f);
        fclose(file);
        return 1;
    }

    size_t bytes_read = fread(f->data, 1, filesize, file);

    if (bytes_read!= filesize) {
        printf("Error reading file: %s\n", filename);
        free(f->name);
        free(f->data);
        free(f);
        fclose(file);
        return 1;
    }

    fclose(file);

    scan_file(f);

    free(f->name);
    free(f->data);
    free(f);

    return 0;
}

void scan_file(File *f) {
    unsigned char *data = f->data;
    int size = f->size;

    for (int i = 0; i < size; i++) {
        if (data[i] == 0x4D5A) { // MZ signature
            printf("Possible virus found in file: %s\n", f->name);
            break;
        }
    }
}