//Falcon-180B DATASET v1.0 Category: File Encyptor ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_KEY_LENGTH 32
#define MAX_FILE_LENGTH 1024

void generate_key(char *key) {
    char charset[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789!@#$%^&*()_+-=[]{}|;:,.<>?/\\";
    int key_length = rand() % MAX_KEY_LENGTH + 1;
    for (int i = 0; i < key_length; i++) {
        key[i] = charset[rand() % strlen(charset)];
    }
    key[key_length] = '\0';
}

void encrypt_file(char *key, char *input_file, char *output_file) {
    FILE *input_fp = fopen(input_file, "rb");
    if (input_fp == NULL) {
        printf("Error: Could not open input file.\n");
        exit(1);
    }

    FILE *output_fp = fopen(output_file, "wb");
    if (output_fp == NULL) {
        printf("Error: Could not open output file.\n");
        exit(2);
    }

    char input_buffer[MAX_FILE_LENGTH];
    char output_buffer[MAX_FILE_LENGTH];
    int input_bytes_read;
    int output_bytes_written;

    while ((input_bytes_read = fread(input_buffer, 1, MAX_FILE_LENGTH, input_fp)) > 0) {
        int output_bytes_to_write = input_bytes_read;
        for (int i = 0; i < input_bytes_read; i++) {
            output_buffer[i] = input_buffer[i] ^ key[i % strlen(key)];
        }
        output_bytes_written = fwrite(output_buffer, 1, output_bytes_to_write, output_fp);
        if (output_bytes_written!= output_bytes_to_write) {
            printf("Error: Could not write to output file.\n");
            exit(3);
        }
    }

    fclose(input_fp);
    fclose(output_fp);
}

int main() {
    char key[MAX_KEY_LENGTH];
    generate_key(key);

    char input_file[100];
    printf("Enter input file name: ");
    scanf("%s", input_file);

    char output_file[100];
    printf("Enter output file name: ");
    scanf("%s", output_file);

    encrypt_file(key, input_file, output_file);

    printf("File encrypted successfully.\n");

    return 0;
}