//Falcon-180B DATASET v1.0 Category: Antivirus scanner ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILE_SIZE (1024 * 1024 * 10) // 10 MB

typedef struct {
    char *name;
    unsigned char *data;
    size_t size;
} FileData;

int main(int argc, char **argv) {
    if (argc < 2) {
        printf("Usage: %s <file>\n", argv[0]);
        return 1;
    }

    char *filename = argv[1];
    FILE *file = fopen(filename, "rb");

    if (!file) {
        printf("Error: could not open file '%s'\n", filename);
        return 2;
    }

    fseek(file, 0, SEEK_END);
    size_t filesize = ftell(file);

    if (filesize > MAX_FILE_SIZE) {
        printf("Error: file '%s' is too large (%zu bytes)\n", filename, filesize);
        fclose(file);
        return 3;
    }

    rewind(file);

    FileData data = { 0 };
    data.name = strdup(filename);
    data.data = malloc(filesize);
    data.size = fread(data.data, 1, filesize, file);

    fclose(file);

    scan_file(&data);

    free(data.data);
    free(data.name);

    return 0;
}

void scan_file(FileData *data) {
    unsigned char *ptr = data->data;
    size_t size = data->size;

    while (size > 0) {
        if (*ptr == 0x4D5A) { // MZ header
            printf("Found MZ header at offset %zu\n", ptr - data->data);
        } else if (*ptr == 0xE9) { // jump instruction
            printf("Found jump instruction at offset %zu\n", ptr - data->data);
        }

        ptr++;
        size--;
    }
}