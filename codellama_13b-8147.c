//Code Llama-13B DATASET v1.0 Category: File Encyptor ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILE_SIZE 1000000
#define KEY 123456

void encrypt_file(FILE *input_file, FILE *output_file) {
    char buffer[MAX_FILE_SIZE];
    int bytes_read = 0;
    int bytes_written = 0;

    while ((bytes_read = fread(buffer, 1, MAX_FILE_SIZE, input_file)) > 0) {
        for (int i = 0; i < bytes_read; i++) {
            buffer[i] = buffer[i] + KEY;
        }
        bytes_written = fwrite(buffer, 1, bytes_read, output_file);
    }
}

void decrypt_file(FILE *input_file, FILE *output_file) {
    char buffer[MAX_FILE_SIZE];
    int bytes_read = 0;
    int bytes_written = 0;

    while ((bytes_read = fread(buffer, 1, MAX_FILE_SIZE, input_file)) > 0) {
        for (int i = 0; i < bytes_read; i++) {
            buffer[i] = buffer[i] - KEY;
        }
        bytes_written = fwrite(buffer, 1, bytes_read, output_file);
    }
}

int main() {
    FILE *input_file = fopen("input.txt", "r");
    FILE *output_file = fopen("output.txt", "w");

    encrypt_file(input_file, output_file);
    fclose(input_file);
    fclose(output_file);

    input_file = fopen("output.txt", "r");
    output_file = fopen("decrypted.txt", "w");

    decrypt_file(input_file, output_file);
    fclose(input_file);
    fclose(output_file);

    return 0;
}