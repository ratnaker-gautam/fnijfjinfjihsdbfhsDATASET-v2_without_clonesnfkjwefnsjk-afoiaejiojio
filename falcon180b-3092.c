//Falcon-180B DATASET v1.0 Category: Cryptography Implementation ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_KEY_SIZE 1024
#define BLOCK_SIZE 16

typedef struct {
    char key[MAX_KEY_SIZE];
    int key_size;
} Key;

typedef struct {
    char *plaintext;
    char *ciphertext;
    int plaintext_size;
    int ciphertext_size;
} Message;

void generate_key(Key *key) {
    char *chars = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789!@#$%^&*()_+";
    int key_size = rand() % MAX_KEY_SIZE + 1;
    for (int i = 0; i < key_size; i++) {
        key->key[i] = chars[rand() % strlen(chars)];
    }
    key->key_size = key_size;
}

void encrypt(Key *key, Message *message) {
    message->ciphertext_size = message->plaintext_size + BLOCK_SIZE - 1;
    message->ciphertext = malloc(message->ciphertext_size + 1);
    memcpy(message->ciphertext, message->plaintext, message->plaintext_size);
    int padding = BLOCK_SIZE - (message->plaintext_size % BLOCK_SIZE);
    message->ciphertext[message->plaintext_size] = padding;
    for (int i = message->plaintext_size + 1; i < message->ciphertext_size; i++) {
        message->ciphertext[i] = 'A';
    }
    message->ciphertext[message->ciphertext_size] = 0;
}

void decrypt(Key *key, Message *message) {
    int padding = message->ciphertext[message->plaintext_size];
    message->plaintext_size = message->ciphertext_size - padding - 1;
    message->plaintext = malloc(message->plaintext_size + 1);
    memcpy(message->plaintext, message->ciphertext, message->plaintext_size);
    message->plaintext[message->plaintext_size] = 0;
}

void xor_string(char *str1, char *str2, char *result) {
    int len = strlen(str1);
    for (int i = 0; i < len; i++) {
        result[i] = str1[i] ^ str2[i];
    }
    result[len] = 0;
}

int main() {
    Key key;
    generate_key(&key);

    Message message;
    message.plaintext = "Hello, world! ";
    message.plaintext_size = strlen(message.plaintext);

    encrypt(&key, &message);
    printf("Encrypted message: %s\n", message.ciphertext);

    decrypt(&key, &message);
    printf("Decrypted message: %s\n", message.plaintext);

    return 0;
}