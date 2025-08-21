//Falcon-180B DATASET v1.0 Category: File Encyptor ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILE_NAME_LEN 256
#define MAX_KEY_LEN 32

typedef struct {
    char file_name[MAX_FILE_NAME_LEN];
    char key[MAX_KEY_LEN];
    FILE* file;
} FileEncryptor;

void init_file_encryptor(FileEncryptor* encryptor, const char* file_name, const char* key) {
    strcpy(encryptor->file_name, file_name);
    strcpy(encryptor->key, key);
    encryptor->file = fopen(file_name, "rb+");
    if (encryptor->file == NULL) {
        printf("Error: could not open file %s\n", file_name);
        exit(1);
    }
}

void close_file_encryptor(FileEncryptor* encryptor) {
    fclose(encryptor->file);
}

void encrypt_file(FileEncryptor* encryptor) {
    char buffer[1024];
    size_t bytes_read;
    size_t bytes_written;
    for (int i = 0; i < strlen(encryptor->key); i++) {
        encryptor->key[i] = encryptor->key[i] + 5;
    }
    rewind(encryptor->file);
    while ((bytes_read = fread(buffer, sizeof(char), sizeof(buffer), encryptor->file)) > 0) {
        for (int i = 0; i < bytes_read; i++) {
            buffer[i] = buffer[i] ^ encryptor->key[i % strlen(encryptor->key)];
        }
        fseek(encryptor->file, -bytes_read, SEEK_CUR);
        bytes_written = fwrite(buffer, sizeof(char), bytes_read, encryptor->file);
        if (bytes_written!= bytes_read) {
            printf("Error: could not write to file %s\n", encryptor->file_name);
            exit(1);
        }
    }
    printf("File %s encrypted successfully!\n", encryptor->file_name);
}

int main() {
    const char* file_name = "test.txt";
    const char* key = "my_secret_key";
    FileEncryptor encryptor;
    init_file_encryptor(&encryptor, file_name, key);
    encrypt_file(&encryptor);
    close_file_encryptor(&encryptor);
    return 0;
}