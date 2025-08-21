//Falcon-180B DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define KEY_SIZE 1024
#define MAX_MSG_LEN 100

typedef struct {
    int public_key[KEY_SIZE];
    int private_key[KEY_SIZE];
} KeyPair;

void generate_keys(KeyPair *key_pair) {
    srand(time(NULL));
    for (int i = 0; i < KEY_SIZE; i++) {
        key_pair->public_key[i] = rand() % 2;
        key_pair->private_key[i] = rand() % 2;
    }
}

void encrypt_message(int message[], int public_key[], int encrypted_message[], int key_size) {
    for (int i = 0; i < key_size; i++) {
        encrypted_message[i] = message[i] ^ public_key[i];
    }
}

void decrypt_message(int encrypted_message[], int private_key[], int decrypted_message[], int key_size) {
    for (int i = 0; i < key_size; i++) {
        decrypted_message[i] = encrypted_message[i] ^ private_key[i];
    }
}

int main() {
    KeyPair key_pair;
    generate_keys(&key_pair);

    char message[MAX_MSG_LEN];
    printf("Enter a message (up to %d characters): ", MAX_MSG_LEN - 1);
    fgets(message, MAX_MSG_LEN, stdin);
    message[strcspn(message, "\n")] = '\0';

    int encrypted_message[KEY_SIZE];
    encrypt_message(message, key_pair.public_key, encrypted_message, KEY_SIZE);

    int decrypted_message[KEY_SIZE];
    decrypt_message(encrypted_message, key_pair.private_key, decrypted_message, KEY_SIZE);

    printf("Encrypted message: ");
    for (int i = 0; i < KEY_SIZE; i++) {
        printf("%d ", encrypted_message[i]);
    }
    printf("\n");

    printf("Decrypted message: %s\n", decrypted_message);

    return 0;
}