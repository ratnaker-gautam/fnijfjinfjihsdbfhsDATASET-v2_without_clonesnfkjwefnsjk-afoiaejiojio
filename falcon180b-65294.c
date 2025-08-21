//Falcon-180B DATASET v1.0 Category: File Encyptor ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_KEY_LENGTH 1000
#define MAX_FILE_SIZE 1000000

typedef struct {
    char key[MAX_KEY_LENGTH];
    int key_length;
    int file_size;
    char encrypted_filename[MAX_FILE_SIZE];
} FileEncryptor;

void generate_random_key(char* key, int length) {
    for (int i = 0; i < length; i++) {
        key[i] = rand() % 26 + 'a';
    }
    key[length] = '\0';
}

void encrypt_file(char* key, char* input_filename, char* output_filename) {
    FILE* input_file = fopen(input_filename, "rb");
    FILE* output_file = fopen(output_filename, "wb");

    if (input_file == NULL || output_file == NULL) {
        printf("Error: Could not open file.\n");
        exit(1);
    }

    char buffer[MAX_FILE_SIZE];
    int buffer_length = 0;

    while ((buffer_length = fread(buffer, sizeof(char), MAX_FILE_SIZE, input_file)) > 0) {
        for (int i = 0; i < buffer_length; i++) {
            char key_char = toupper(key[i % strlen(key)]);
            buffer[i] = (isalpha(buffer[i]))? (((buffer[i] + key_char - 'A') % 26) + 'A') : buffer[i];
        }
        fwrite(buffer, sizeof(char), buffer_length, output_file);
    }

    fclose(input_file);
    fclose(output_file);
}

int main() {
    FileEncryptor encryptor;
    char key[MAX_KEY_LENGTH];
    char input_filename[MAX_FILE_SIZE];
    char output_filename[MAX_FILE_SIZE];

    printf("Enter the name of the file to encrypt: ");
    scanf("%s", input_filename);

    printf("Enter the name of the encrypted file: ");
    scanf("%s", output_filename);

    printf("Enter the encryption key: ");
    scanf("%s", key);

    encryptor.key_length = strlen(key);
    encryptor.file_size = strlen(input_filename);

    strcpy(encryptor.key, key);
    strcpy(encryptor.encrypted_filename, output_filename);

    encrypt_file(encryptor.key, input_filename, encryptor.encrypted_filename);

    printf("File encrypted successfully!\n");

    return 0;
}