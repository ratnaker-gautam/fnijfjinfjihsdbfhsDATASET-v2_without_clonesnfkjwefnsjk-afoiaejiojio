//Falcon-180B DATASET v1.0 Category: Encryption ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_KEY_LENGTH 100
#define KEY_NOT_SET -1
#define ENCRYPT 0
#define DECRYPT 1

typedef struct {
    char key[MAX_KEY_LENGTH];
    int key_length;
    int mode;
} encryption_t;

void set_key(encryption_t* enc, char* key, int key_length) {
    strncpy(enc->key, key, MAX_KEY_LENGTH);
    enc->key_length = key_length;
    enc->mode = ENCRYPT;
}

void set_decrypt_key(encryption_t* enc, char* key, int key_length) {
    strncpy(enc->key, key, MAX_KEY_LENGTH);
    enc->key_length = key_length;
    enc->mode = DECRYPT;
}

void encrypt(encryption_t* enc, char* message, int message_length, char* result, int* result_length) {
    int i, j;
    for(i = 0, j = 0; i < message_length; i++) {
        if(enc->mode == ENCRYPT) {
            result[j++] = message[i] ^ enc->key[i % enc->key_length];
        } else {
            result[j++] = message[i] ^ enc->key[(i - 1) % enc->key_length];
        }
    }
    *result_length = j;
}

void decrypt(encryption_t* enc, char* message, int message_length, char* result, int* result_length) {
    int i, j;
    for(i = 0, j = 0; i < message_length; i++) {
        if(enc->mode == DECRYPT) {
            result[j++] = message[i] ^ enc->key[(i - 1) % enc->key_length];
        } else {
            result[j++] = message[i] ^ enc->key[i % enc->key_length];
        }
    }
    *result_length = j;
}

int main() {
    encryption_t enc;
    char message[1000];
    char result[1000];
    int message_length;
    int result_length;
    int i;

    set_key(&enc, "secret_key", 8);
    printf("Enter message to encrypt: ");
    scanf("%s", message);
    message_length = strlen(message);
    encrypt(&enc, message, message_length, result, &result_length);
    printf("Encrypted message: %s\n", result);

    set_decrypt_key(&enc, "secret_key", 8);
    printf("Enter encrypted message to decrypt: ");
    scanf("%s", result);
    result_length = strlen(result);
    decrypt(&enc, result, result_length, message, &message_length);
    printf("Decrypted message: %s\n", message);

    return 0;
}