//Falcon-180B DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 1000
#define PRIME_NUMBER 23

typedef struct {
    int public_key[MAX_SIZE];
    int private_key[MAX_SIZE];
} KeyPair;

void generate_keys(KeyPair* key_pair) {
    int i;
    for (i = 0; i < MAX_SIZE; i++) {
        key_pair->public_key[i] = rand() % PRIME_NUMBER;
        key_pair->private_key[i] = rand() % PRIME_NUMBER;
    }
}

void encrypt(int* message, int message_size, KeyPair* public_key) {
    int i;
    for (i = 0; i < message_size; i++) {
        message[i] = (public_key->public_key[i] * message[i]) % PRIME_NUMBER;
    }
}

void decrypt(int* encrypted_message, int encrypted_message_size, KeyPair* private_key) {
    int i;
    for (i = 0; i < encrypted_message_size; i++) {
        encrypted_message[i] = (encrypted_message[i] * private_key->private_key[i]) % PRIME_NUMBER;
    }
}

int main() {
    KeyPair key_pair;
    generate_keys(&key_pair);

    char message[MAX_SIZE];
    printf("Enter message to encrypt: ");
    scanf("%s", message);

    int message_size = strlen(message);
    int encrypted_message[MAX_SIZE];
    encrypt(message, message_size, &key_pair);

    printf("Encrypted message: ");
    for (int i = 0; i < message_size; i++) {
        printf("%d ", encrypted_message[i]);
    }
    printf("\n");

    int decrypted_message[MAX_SIZE];
    decrypt(encrypted_message, message_size, &key_pair);

    printf("Decrypted message: %s\n", decrypted_message);

    return 0;
}