//MISTRAL-7B DATASET v1.0 Category: File Encyptor ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define KEY 3

void encrypt_char(char *input, int index) {
    char encrypted_char;
    if (isalpha(*(input + index))) {
        if (isupper(*(input + index))) {
            encrypted_char = ((*(input + index) - 'A' + KEY) % 26) + 'A';
        } else {
            encrypted_char = ((*(input + index) - 'a' + KEY) % 26) + 'a';
        }
        *(input + index) = encrypted_char;
    }
}

bool encrypt_file(const char *input_file_path, const char *output_file_path) {
    FILE *input_file = fopen(input_file_path, "rb");
    if (input_file == NULL) {
        perror("Error opening input file.\n");
        return false;
    }

    FILE *output_file = fopen(output_file_path, "wb");
    if (output_file == NULL) {
        perror("Error opening output file.\n");
        fclose(input_file);
        return false;
    }

    char buffer[256];
    size_t bytes_read;
    while ((bytes_read = fread(buffer, sizeof(char), sizeof(buffer), input_file)) > 0) {
        for (int i = 0; i < bytes_read; ++i) {
            encrypt_char(buffer, i);
        }
        fwrite(buffer, sizeof(char), bytes_read, output_file);
    }

    fclose(input_file);
    fclose(output_file);

    return true;
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        printf("Usage: %s <input_file> <output_file>\n", argv[0]);
        return 1;
    }

    if (!encrypt_file(argv[1], argv[2])) {
        perror("Error encrypting file.\n");
        return 1;
    }

    printf("File encrypted successfully.\n");
    return 0;
}