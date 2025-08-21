//GEMINI-pro DATASET v1.0 Category: File Encyptor ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main() {
    char *filename = "secret.txt";
    char *key = "hunter2";
    int key_len = strlen(key);

    FILE *fp = fopen(filename, "rb");
    if (fp == NULL) {
        perror("Error opening file");
        return EXIT_FAILURE;
    }

    fseek(fp, 0, SEEK_END);
    long file_size = ftell(fp);
    rewind(fp);

    char *buffer = malloc(file_size);
    if (buffer == NULL) {
        perror("Error allocating memory");
        fclose(fp);
        return EXIT_FAILURE;
    }

    size_t bytes_read = fread(buffer, 1, file_size, fp);
    if (bytes_read != file_size) {
        perror("Error reading file");
        free(buffer);
        fclose(fp);
        return EXIT_FAILURE;
    }

    fclose(fp);

    for (long i = 0; i < file_size; i++) {
        buffer[i] ^= key[i % key_len];
    }

    fp = fopen(filename, "wb");
    if (fp == NULL) {
        perror("Error opening file");
        free(buffer);
        return EXIT_FAILURE;
    }

    size_t bytes_written = fwrite(buffer, 1, file_size, fp);
    if (bytes_written != file_size) {
        perror("Error writing file");
        free(buffer);
        fclose(fp);
        return EXIT_FAILURE;
    }

    fclose(fp);
    free(buffer);

    return EXIT_SUCCESS;
}