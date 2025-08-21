//Falcon-180B DATASET v1.0 Category: File Encyptor ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILE_NAME_LEN 1000
#define MAX_FILE_CONTENTS_LEN 1000000
#define MAX_KEY_LEN 100

typedef struct {
    char file_name[MAX_FILE_NAME_LEN];
    char file_contents[MAX_FILE_CONTENTS_LEN];
    char key[MAX_KEY_LEN];
    int is_encrypted;
} File;

void generate_key(char* key, int key_len) {
    for (int i = 0; i < key_len; i++) {
        key[i] = rand() % 26 + 'a';
    }
    key[key_len - 1] = '\0';
}

void encrypt_file(File* file, char* key) {
    int file_contents_len = strlen(file->file_contents);
    for (int i = 0; i < file_contents_len; i++) {
        char c = file->file_contents[i];
        if (isalpha(c)) {
            c = (c - 'a' + (int)key[i % strlen(key)]) % 26 + 'a';
        }
        file->file_contents[i] = c;
    }
    file->is_encrypted = 1;
}

void decrypt_file(File* file, char* key) {
    int file_contents_len = strlen(file->file_contents);
    for (int i = 0; i < file_contents_len; i++) {
        char c = file->file_contents[i];
        if (isalpha(c)) {
            c = (c - (int)key[i % strlen(key)] + 26) % 26 + 'a';
        }
        file->file_contents[i] = c;
    }
    file->is_encrypted = 0;
}

int main() {
    File file;
    strcpy(file.file_name, "example.txt");
    strcpy(file.file_contents, "Hello, world!");
    generate_key(file.key, strlen(file.key));
    encrypt_file(&file, file.key);
    printf("Encrypted file contents: %s\n", file.file_contents);
    decrypt_file(&file, file.key);
    printf("Decrypted file contents: %s\n", file.file_contents);
    return 0;
}