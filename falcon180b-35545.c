//Falcon-180B DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define PUBLIC_KEY_SIZE 256
#define PRIVATE_KEY_SIZE 512
#define MESSAGE_SIZE 1024

typedef struct {
    char public_key[PUBLIC_KEY_SIZE];
    char private_key[PRIVATE_KEY_SIZE];
} KeyPair;

void generate_keys(KeyPair* key_pair) {
    srand(time(NULL));

    // Generate random private key
    for (int i = 0; i < PRIVATE_KEY_SIZE; i++) {
        key_pair->private_key[i] = rand() % 256;
    }

    // Generate public key from private key
    char temp_key[PRIVATE_KEY_SIZE];
    memcpy(temp_key, key_pair->private_key, PRIVATE_KEY_SIZE);
    for (int i = 0; i < PUBLIC_KEY_SIZE; i++) {
        key_pair->public_key[i] = temp_key[i * 2] ^ temp_key[i * 2 + 1];
    }
}

void encrypt_message(char* message, KeyPair* key_pair) {
    for (int i = 0; i < strlen(message); i++) {
        message[i] ^= key_pair->public_key[i % PUBLIC_KEY_SIZE];
    }
}

void decrypt_message(char* encrypted_message, KeyPair* key_pair) {
    for (int i = 0; i < strlen(encrypted_message); i++) {
        encrypted_message[i] ^= key_pair->private_key[i % PRIVATE_KEY_SIZE];
    }
}

int main() {
    KeyPair key_pair;
    generate_keys(&key_pair);

    char message[MESSAGE_SIZE];
    printf("Enter message to encrypt: ");
    scanf("%s", message);

    encrypt_message(message, &key_pair);
    printf("Encrypted message: %s\n", message);

    decrypt_message(message, &key_pair);
    printf("Decrypted message: %s\n", message);

    return 0;
}