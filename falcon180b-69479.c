//Falcon-180B DATASET v1.0 Category: Antivirus scanner ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILE_SIZE (1024 * 1024) // 1 MB

typedef struct {
    char *name;
    size_t size;
    unsigned char *data;
} File;

int main(int argc, char **argv) {
    if (argc < 2) {
        printf("Usage: %s <file>\n", argv[0]);
        return 1;
    }

    char *filename = argv[1];
    FILE *fp = fopen(filename, "rb");
    if (!fp) {
        printf("Error opening file '%s'\n", filename);
        return 1;
    }

    fseek(fp, 0, SEEK_END);
    size_t filesize = ftell(fp);
    if (filesize > MAX_FILE_SIZE) {
        printf("File is too large (%zu bytes)\n", filesize);
        fclose(fp);
        return 1;
    }

    rewind(fp);
    File file = {.name = filename,.size = filesize };
    file.data = malloc(filesize);
    if (!file.data) {
        printf("Error allocating memory for file data\n");
        fclose(fp);
        return 1;
    }

    size_t bytes_read = fread(file.data, 1, filesize, fp);
    if (bytes_read!= filesize) {
        printf("Error reading file data\n");
        free(file.data);
        fclose(fp);
        return 1;
    }

    fclose(fp);

    scan_file(&file);

    free(file.data);
    return 0;
}

void scan_file(File *file) {
    unsigned char *data = file->data;
    size_t filesize = file->size;

    for (size_t i = 0; i < filesize; i++) {
        if (data[i] == 0x4D5A) { // MZ signature
            if (data[i + 1] == 0x90 && data[i + 2] == 0x00 && data[i + 3] == 0x03) { // PE signature
                printf("Possible virus detected in file '%s'\n", file->name);
            }
        }
    }
}