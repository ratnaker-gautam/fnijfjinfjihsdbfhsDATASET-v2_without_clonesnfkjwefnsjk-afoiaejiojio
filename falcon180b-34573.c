//Falcon-180B DATASET v1.0 Category: Data recovery tool ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILE_NAME_LENGTH 100
#define MAX_FILE_SIZE 1024 * 1024 * 10 // 10 MB

typedef struct {
    char name[MAX_FILE_NAME_LENGTH];
    size_t size;
    char *data;
} file_t;

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s [filename]\n", argv[0]);
        return 1;
    }

    char *filename = argv[1];
    FILE *fp = fopen(filename, "rb");

    if (fp == NULL) {
        printf("Error: could not open file '%s'\n", filename);
        return 1;
    }

    fseek(fp, 0, SEEK_END);
    size_t file_size = ftell(fp);

    if (file_size == 0) {
        printf("Error: file '%s' is empty\n", filename);
        fclose(fp);
        return 1;
    }

    if (file_size > MAX_FILE_SIZE) {
        printf("Error: file '%s' is too large (max size: %d bytes)\n", filename, MAX_FILE_SIZE);
        fclose(fp);
        return 1;
    }

    file_t *file = malloc(sizeof(file_t));
    if (file == NULL) {
        printf("Error: could not allocate memory for file data\n");
        fclose(fp);
        return 1;
    }

    fseek(fp, 0, SEEK_SET);
    file->size = file_size;
    file->data = malloc(file_size);
    if (file->data == NULL) {
        printf("Error: could not allocate memory for file data\n");
        free(file);
        fclose(fp);
        return 1;
    }

    size_t bytes_read = fread(file->data, 1, file_size, fp);
    if (bytes_read!= file_size) {
        printf("Error: could not read entire file\n");
        free(file->data);
        free(file);
        fclose(fp);
        return 1;
    }

    fclose(fp);

    printf("File '%s' recovered successfully:\n", filename);
    printf("Size: %d bytes\n", file_size);
    printf("Contents:\n");

    for (int i = 0; i < file_size; i++) {
        if (i % 16 == 0) {
            printf("\n");
        }
        printf("%02X ", (unsigned char)file->data[i]);
    }

    free(file->data);
    free(file);

    return 0;
}