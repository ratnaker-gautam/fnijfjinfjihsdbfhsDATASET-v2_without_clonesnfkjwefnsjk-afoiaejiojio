//Falcon-180B DATASET v1.0 Category: Cryptography Implementation ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_KEY_SIZE 64
#define MAX_BLOCK_SIZE 1024

typedef struct {
    char key[MAX_KEY_SIZE];
    int key_size;
    int mode;
} crypt_t;

void generate_key(char* key, int key_size) {
    for (int i = 0; i < key_size; i++) {
        key[i] = rand() % 256;
    }
}

void encrypt(crypt_t* crypt, char* input, char* output) {
    int key_index = 0;
    for (int i = 0; i < strlen(input); i++) {
        if (key_index == crypt->key_size) {
            key_index = 0;
        }
        output[i] = input[i] ^ crypt->key[key_index];
        key_index++;
    }
}

void decrypt(crypt_t* crypt, char* input, char* output) {
    int key_index = 0;
    for (int i = 0; i < strlen(input); i++) {
        if (key_index == crypt->key_size) {
            key_index = 0;
        }
        output[i] = input[i] ^ crypt->key[key_index];
        key_index++;
    }
}

void test_crypt(crypt_t* crypt) {
    char input[MAX_BLOCK_SIZE];
    char output[MAX_BLOCK_SIZE];

    printf("Testing encryption/decryption...\n");
    strcpy(input, "The quick brown fox jumps over the lazy dog. ");
    encrypt(crypt, input, output);
    decrypt(crypt, output, output);
    printf("Encrypted: %s\n", output);
    printf("Decrypted: %s\n", output);
}

int main() {
    srand(time(NULL));

    crypt_t crypt;
    generate_key(crypt.key, MAX_KEY_SIZE);
    crypt.key_size = MAX_KEY_SIZE;
    crypt.mode = 0;

    test_crypt(&crypt);

    return 0;
}