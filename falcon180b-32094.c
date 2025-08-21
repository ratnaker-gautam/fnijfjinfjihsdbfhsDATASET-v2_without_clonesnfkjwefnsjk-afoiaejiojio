//Falcon-180B DATASET v1.0 Category: File Encyptor ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_KEY_SIZE 10
#define MAX_FILE_NAME_SIZE 50
#define MAX_FILE_SIZE 1000000 // 1 MB

typedef struct {
    char key[MAX_KEY_SIZE + 1];
    int key_size;
    char output_file_name[MAX_FILE_NAME_SIZE + 1];
} encryption_parameters;

void read_key(encryption_parameters* params) {
    char input_key[MAX_KEY_SIZE + 1];
    printf("Enter encryption key: ");
    fgets(input_key, MAX_KEY_SIZE + 1, stdin);
    params->key_size = strlen(input_key);
    strncpy(params->key, input_key, MAX_KEY_SIZE);
    params->key[params->key_size] = '\0';
}

void read_file_name(encryption_parameters* params) {
    char input_file_name[MAX_FILE_NAME_SIZE + 1];
    printf("Enter output file name: ");
    fgets(input_file_name, MAX_FILE_NAME_SIZE + 1, stdin);
    strncpy(params->output_file_name, input_file_name, MAX_FILE_NAME_SIZE);
    params->output_file_name[MAX_FILE_NAME_SIZE] = '\0';
}

void encrypt_file(encryption_parameters* params) {
    FILE* input_file = fopen(params->output_file_name, "wb");
    if (input_file == NULL) {
        printf("Error: could not create output file.\n");
        exit(1);
    }

    FILE* output_file = fopen(params->output_file_name, "wb");
    if (output_file == NULL) {
        printf("Error: could not create output file.\n");
        exit(1);
    }

    FILE* input_file_to_encrypt = fopen("input_file.txt", "rb");
    if (input_file_to_encrypt == NULL) {
        printf("Error: could not open input file.\n");
        exit(1);
    }

    char input_buffer[MAX_FILE_SIZE];
    char output_buffer[MAX_FILE_SIZE];
    int input_buffer_size;
    int output_buffer_size;

    while ((input_buffer_size = fread(input_buffer, 1, MAX_FILE_SIZE, input_file_to_encrypt)) > 0) {
        for (int i = 0; i < input_buffer_size; i++) {
            output_buffer[i] = input_buffer[i] ^ (params->key[i % params->key_size]);
        }
        output_buffer_size = input_buffer_size;
        fwrite(output_buffer, 1, output_buffer_size, output_file);
    }

    fclose(input_file_to_encrypt);
    fclose(output_file);
    fclose(input_file);

    printf("File encrypted successfully!\n");
}

int main() {
    encryption_parameters params;
    read_key(&params);
    read_file_name(&params);
    encrypt_file(&params);
    return 0;
}