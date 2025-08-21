//Falcon-180B DATASET v1.0 Category: Data recovery tool ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILE_NAME_LENGTH 256
#define MAX_FILE_SIZE 1024 * 1024 * 100 // 100 MB

typedef struct {
    char *filename;
    char *data;
    size_t size;
} File;

int main(int argc, char **argv) {
    if (argc < 2) {
        printf("Usage: %s <file>\n", argv[0]);
        return 1;
    }

    char *filename = argv[1];
    FILE *fp = fopen(filename, "rb");
    if (fp == NULL) {
        printf("Error: could not open file %s\n", filename);
        return 1;
    }

    fseek(fp, 0, SEEK_END);
    size_t file_size = ftell(fp);
    rewind(fp);

    if (file_size == 0 || file_size > MAX_FILE_SIZE) {
        printf("Error: file size must be between 1 byte and %d bytes\n", MAX_FILE_SIZE);
        fclose(fp);
        return 1;
    }

    char *file_data = malloc(file_size);
    if (file_data == NULL) {
        printf("Error: could not allocate memory for file data\n");
        fclose(fp);
        return 1;
    }

    size_t bytes_read = fread(file_data, 1, file_size, fp);
    if (bytes_read!= file_size) {
        printf("Error: could not read file data\n");
        free(file_data);
        fclose(fp);
        return 1;
    }

    fclose(fp);

    printf("File data recovered successfully:\n");
    printf("Filename: %s\n", filename);
    printf("File size: %d bytes\n", (int) file_size);
    printf("File data:\n%s\n", file_data);

    free(file_data);
    return 0;
}