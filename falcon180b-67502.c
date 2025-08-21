//Falcon-180B DATASET v1.0 Category: File Encyptor ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_KEY_LENGTH 32
#define MAX_FILE_NAME_LENGTH 1024

typedef struct {
    char key[MAX_KEY_LENGTH];
    int file_name_length;
    char file_name[MAX_FILE_NAME_LENGTH];
} FileEncryptor;

void generate_random_key(FileEncryptor* encryptor) {
    for (int i = 0; i < MAX_KEY_LENGTH; i++) {
        encryptor->key[i] = rand() % 26 + 'a';
    }
    encryptor->key[MAX_KEY_LENGTH-1] = '\0';
}

void encrypt_file(FileEncryptor* encryptor) {
    FILE* input_file = fopen(encryptor->file_name, "rb");
    if (input_file == NULL) {
        printf("Error: Could not open file '%s' for reading.\n", encryptor->file_name);
        exit(1);
    }

    FILE* output_file = fopen("encrypted_file.txt", "wb");
    if (output_file == NULL) {
        printf("Error: Could not create file 'encrypted_file.txt' for writing.\n");
        fclose(input_file);
        exit(1);
    }

    char input_buffer[1024];
    char output_buffer[1024];
    int input_buffer_length = 0;
    int output_buffer_length = 0;

    while (fread(input_buffer, sizeof(char), sizeof(input_buffer), input_file)!= 0) {
        for (int i = 0; i < sizeof(input_buffer); i++) {
            output_buffer[output_buffer_length++] = input_buffer[i] ^ encryptor->key[i % MAX_KEY_LENGTH];
        }
        fwrite(output_buffer, sizeof(char), output_buffer_length, output_file);
        output_buffer_length = 0;
    }

    if (output_buffer_length > 0) {
        fwrite(output_buffer, sizeof(char), output_buffer_length, output_file);
    }

    fclose(input_file);
    fclose(output_file);

    printf("File '%s' successfully encrypted.\n", encryptor->file_name);
}

int main() {
    FileEncryptor encryptor;
    encryptor.file_name_length = 0;
    strcpy(encryptor.file_name, "input_file.txt");
    generate_random_key(&encryptor);

    encrypt_file(&encryptor);

    return 0;
}