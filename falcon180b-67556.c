//Falcon-180B DATASET v1.0 Category: File Encyptor ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_KEY_SIZE 128
#define MAX_FILE_SIZE 1024 * 1024 * 10 // 10 MB

typedef struct {
    char key[MAX_KEY_SIZE];
    int key_len;
    char filename[MAX_FILE_SIZE];
    int filename_len;
} config_t;

void read_config(config_t* config) {
    printf("Enter the key to encrypt the file: ");
    scanf("%s", config->key);
    config->key_len = strlen(config->key);

    printf("Enter the name of the file to encrypt: ");
    scanf("%s", config->filename);
    config->filename_len = strlen(config->filename);
}

void encrypt_file(config_t* config) {
    FILE* input_file = fopen(config->filename, "rb");
    if (input_file == NULL) {
        printf("Error: Could not open file %s\n", config->filename);
        exit(1);
    }

    FILE* output_file = fopen("encrypted.bin", "wb");
    if (output_file == NULL) {
        printf("Error: Could not create output file\n");
        exit(1);
    }

    char buffer[1024];
    int buffer_len = 0;

    while (fread(buffer + buffer_len, 1, 1024 - buffer_len, input_file) > 0) {
        buffer_len += fread(buffer + buffer_len, 1, 1024 - buffer_len, input_file);

        for (int i = 0; i < buffer_len; i++) {
            buffer[i] ^= config->key[i % config->key_len];
        }

        fwrite(buffer, 1, buffer_len, output_file);
        buffer_len = 0;
    }

    fclose(input_file);
    fclose(output_file);

    printf("File %s has been encrypted successfully!\n", config->filename);
}

int main() {
    config_t config;
    read_config(&config);
    encrypt_file(&config);

    return 0;
}