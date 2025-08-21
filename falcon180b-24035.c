//Falcon-180B DATASET v1.0 Category: File Encyptor ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_KEY_LENGTH 100
#define MAX_FILE_LENGTH 1000000

typedef struct {
    char key[MAX_KEY_LENGTH];
    int key_length;
    char file_name[MAX_FILE_LENGTH];
} file_encryptor_t;

void generate_key(file_encryptor_t* encryptor) {
    char key[MAX_KEY_LENGTH];
    int key_length;
    do {
        key_length = rand() % MAX_KEY_LENGTH + 1;
        sprintf(key, "%.*s", key_length, "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789");
    } while (strlen(key)!= key_length);

    strcpy(encryptor->key, key);
    encryptor->key_length = key_length;
}

void encrypt_file(file_encryptor_t* encryptor) {
    FILE* input_file = fopen(encryptor->file_name, "rb");
    if (input_file == NULL) {
        printf("Error opening input file.\n");
        exit(1);
    }

    FILE* output_file = fopen("encrypted.txt", "wb");
    if (output_file == NULL) {
        printf("Error opening output file.\n");
        exit(1);
    }

    char buffer[1024];
    int buffer_length;
    while ((buffer_length = fread(buffer, 1, sizeof(buffer), input_file)) > 0) {
        for (int i = 0; i < buffer_length; i++) {
            char c = buffer[i];
            c = (c + encryptor->key[i % encryptor->key_length]) % 256;
            fwrite(&c, 1, 1, output_file);
        }
    }

    fclose(input_file);
    fclose(output_file);

    printf("File encrypted successfully.\n");
}

int main() {
    file_encryptor_t encryptor;

    printf("Enter the name of the file to encrypt: ");
    scanf("%s", encryptor.file_name);

    generate_key(&encryptor);

    printf("Enter the key to encrypt the file: ");
    scanf("%s", encryptor.key);

    encrypt_file(&encryptor);

    return 0;
}