//Falcon-180B DATASET v1.0 Category: Encryption ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define KEY_LENGTH 16
#define BLOCK_SIZE 8

typedef struct {
    char key[KEY_LENGTH];
    char iv[BLOCK_SIZE];
} encryption_params;

void generate_key(char* key) {
    int i;
    for(i=0; i<KEY_LENGTH; i++) {
        key[i] = rand()%26 + 'a';
    }
    key[KEY_LENGTH-1] = '\0';
}

void generate_iv(char* iv) {
    int i;
    for(i=0; i<BLOCK_SIZE; i++) {
        iv[i] = rand()%26 + 'a';
    }
    iv[BLOCK_SIZE-1] = '\0';
}

void encrypt(char* plaintext, char* key, char* iv, char* ciphertext) {
    int i, j;
    char temp[BLOCK_SIZE];
    for(i=0; i<strlen(plaintext); i+=BLOCK_SIZE) {
        strncpy(temp, plaintext+i, BLOCK_SIZE);
        temp[BLOCK_SIZE-1] = '\0';
        for(j=0; j<BLOCK_SIZE; j++) {
            plaintext[i+j] = temp[j] ^ key[j];
        }
    }
    strncpy(ciphertext, plaintext, strlen(plaintext));
}

void decrypt(char* ciphertext, char* key, char* iv, char* plaintext) {
    int i, j;
    char temp[BLOCK_SIZE];
    for(i=0; i<strlen(ciphertext); i+=BLOCK_SIZE) {
        strncpy(temp, ciphertext+i, BLOCK_SIZE);
        temp[BLOCK_SIZE-1] = '\0';
        for(j=0; j<BLOCK_SIZE; j++) {
            plaintext[i+j] = temp[j] ^ key[j];
        }
    }
    strncpy(ciphertext, plaintext, strlen(plaintext));
}

int main() {
    encryption_params params;
    char plaintext[100], ciphertext[100];
    char key[KEY_LENGTH], iv[BLOCK_SIZE];

    srand(time(NULL));
    generate_key(key);
    generate_iv(iv);

    strcpy(plaintext, "Hello, World!");
    encrypt(plaintext, key, iv, ciphertext);
    printf("Encrypted message: %s\n", ciphertext);

    strcpy(ciphertext, "Encrypted message: ");
    decrypt(ciphertext, key, iv, plaintext);
    printf("Decrypted message: %s\n", plaintext);

    return 0;
}