//Falcon-180B DATASET v1.0 Category: Encryption ; Style: modular
#include <stdio.h>
#include <string.h>

#define MAX_KEY_LENGTH 100
#define MAX_BLOCK_SIZE 16

typedef struct {
    char key[MAX_KEY_LENGTH];
    int key_length;
} encryption_key_t;

void generate_random_key(encryption_key_t* key) {
    const char valid_chars[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789";
    for (int i = 0; i < MAX_KEY_LENGTH; i++) {
        key->key[i] = valid_chars[rand() % strlen(valid_chars)];
    }
    key->key_length = MAX_KEY_LENGTH;
}

void encrypt(encryption_key_t* key, char* plaintext, char* ciphertext) {
    int plaintext_length = strlen(plaintext);
    int ciphertext_length = plaintext_length + 1;

    ciphertext[ciphertext_length - 1] = '\0';

    for (int i = 0; i < plaintext_length; i++) {
        ciphertext[i] = plaintext[i] ^ key->key[i % key->key_length];
    }
}

void decrypt(encryption_key_t* key, char* ciphertext, char* plaintext) {
    int ciphertext_length = strlen(ciphertext);

    for (int i = 0; i < ciphertext_length; i++) {
        plaintext[i] = ciphertext[i] ^ key->key[i % key->key_length];
    }

    plaintext[ciphertext_length] = '\0';
}

int main() {
    encryption_key_t key;
    generate_random_key(&key);

    char plaintext[] = "This is a secret message";
    char ciphertext[MAX_BLOCK_SIZE];

    encrypt(&key, plaintext, ciphertext);

    printf("Plaintext: %s\n", plaintext);
    printf("Ciphertext: %s\n", ciphertext);

    char decrypted_text[MAX_BLOCK_SIZE];

    decrypt(&key, ciphertext, decrypted_text);

    printf("Decrypted text: %s\n", decrypted_text);

    return 0;
}