//Code Llama-13B DATASET v1.0 Category: File Encyptor ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILE_SIZE 1024

void encrypt_file(char *file_name, char *key) {
    FILE *fp = fopen(file_name, "r");
    if (!fp) {
        printf("Could not open file for reading\n");
        return;
    }

    char *buffer = malloc(MAX_FILE_SIZE);
    if (!buffer) {
        printf("Could not allocate memory for buffer\n");
        fclose(fp);
        return;
    }

    size_t file_size = 0;
    while (fgets(buffer, MAX_FILE_SIZE, fp) != NULL) {
        file_size += strlen(buffer);
    }

    fseek(fp, 0, SEEK_SET);

    char *encrypted_buffer = malloc(file_size);
    if (!encrypted_buffer) {
        printf("Could not allocate memory for encrypted buffer\n");
        fclose(fp);
        return;
    }

    for (size_t i = 0; i < file_size; i++) {
        encrypted_buffer[i] = buffer[i] + key[i % strlen(key)];
    }

    FILE *encrypted_fp = fopen("encrypted_file.txt", "w");
    if (!encrypted_fp) {
        printf("Could not open file for writing\n");
        fclose(fp);
        return;
    }

    fwrite(encrypted_buffer, 1, file_size, encrypted_fp);
    fclose(encrypted_fp);

    fclose(fp);
    free(buffer);
    free(encrypted_buffer);
}

int main() {
    char *file_name = "example.txt";
    char *key = "secret_key";

    encrypt_file(file_name, key);

    return 0;
}