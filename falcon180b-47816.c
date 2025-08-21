//Falcon-180B DATASET v1.0 Category: File Encyptor ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_KEY_SIZE 32
#define MAX_FILE_SIZE 1024 * 1024 * 10 // 10 MB

typedef struct {
    char key[MAX_KEY_SIZE];
    FILE *file;
} FileEncryptor;

void generate_key(char *key) {
    srand(time(NULL));
    for (int i = 0; i < MAX_KEY_SIZE; i++) {
        key[i] = rand() % 26 + 'a';
    }
    key[MAX_KEY_SIZE - 1] = '\0';
}

int encrypt_file(FileEncryptor *encryptor) {
    char buffer[4096];
    int bytes_read;
    while ((bytes_read = fread(buffer, 1, sizeof(buffer), encryptor->file)) > 0) {
        for (int i = 0; i < bytes_read; i++) {
            buffer[i] ^= encryptor->key[i % MAX_KEY_SIZE];
        }
        fwrite(buffer, 1, bytes_read, encryptor->file);
    }
    return 0;
}

int decrypt_file(FileEncryptor *encryptor) {
    char buffer[4096];
    int bytes_read;
    while ((bytes_read = fread(buffer, 1, sizeof(buffer), encryptor->file)) > 0) {
        for (int i = 0; i < bytes_read; i++) {
            buffer[i] ^= encryptor->key[i % MAX_KEY_SIZE];
        }
        fwrite(buffer, 1, bytes_read, encryptor->file);
    }
    return 0;
}

int main() {
    char key[MAX_KEY_SIZE];
    generate_key(key);

    FILE *file_in = fopen("input.txt", "rb");
    FILE *file_out = fopen("output.txt", "wb");

    if (file_in == NULL || file_out == NULL) {
        printf("Error: Could not open file.\n");
        return 1;
    }

    FileEncryptor encryptor = {
       .key = key,
       .file = file_in
    };

    int encrypt_result = encrypt_file(&encryptor);
    if (encrypt_result!= 0) {
        printf("Error: Encryption failed.\n");
        return encrypt_result;
    }

    encryptor.file = file_out;
    int decrypt_result = decrypt_file(&encryptor);
    if (decrypt_result!= 0) {
        printf("Error: Decryption failed.\n");
        return decrypt_result;
    }

    fclose(file_in);
    fclose(file_out);

    printf("File encryption and decryption successful.\n");
    return 0;
}