//MISTRAL-7B DATASET v1.0 Category: File Encyptor ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define KEY 3
#define FILE_NAME_SIZE 100

void encrypt_char(char *str, int length) {
    for (int i = 0; i < length; i++) {
        if (str[i] >= 'A' && str[i] <= 'Z') {
            str[i] = ((str[i] - 'A' + KEY) % 26) + 'A';
        } else if (str[i] >= 'a' && str[i] <= 'z') {
            str[i] = ((str[i] - 'a' + KEY) % 26) + 'a';
        }
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "rb");
    if (!file) {
        perror("Error opening file");
        return 1;
    }

    fseek(file, 0, SEEK_END);
    long file_size = ftell(file);
    fseek(file, 0, SEEK_SET);

    char *buffer = malloc(file_size);
    if (!buffer) {
        perror("Error allocating memory");
        fclose(file);
        return 1;
    }

    size_t bytes_read = fread(buffer, 1, file_size, file);
    if (bytes_read != file_size) {
        perror("Error reading file");
        free(buffer);
        fclose(file);
        return 1;
    }

    encrypt_char(buffer, file_size);

    FILE *output_file = fopen("encrypted.bin", "wb");
    if (!output_file) {
        perror("Error creating output file");
        free(buffer);
        fclose(file);
        return 1;
    }

    size_t bytes_written = fwrite(buffer, 1, file_size, output_file);
    if (bytes_written != file_size) {
        perror("Error writing to output file");
        free(buffer);
        fclose(file);
        fclose(output_file);
        return 1;
    }

    free(buffer);
    fclose(file);
    fclose(output_file);

    printf("File %s encrypted successfully.\n", argv[1]);

    return 0;
}