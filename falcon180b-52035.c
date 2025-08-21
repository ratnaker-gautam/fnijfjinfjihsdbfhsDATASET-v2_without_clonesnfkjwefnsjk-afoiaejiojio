//Falcon-180B DATASET v1.0 Category: Modern Encryption ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_KEY_SIZE 100
#define MAX_MSG_SIZE 1000

// Function to generate a random key of given size
void generate_key(char* key, int size) {
    srand(time(NULL));
    for (int i = 0; i < size; i++) {
        key[i] = rand() % 26 + 'a';
    }
    key[size] = '\0';
}

// Function to encrypt the given message using the given key
void encrypt(char* msg, char* key) {
    for (int i = 0; msg[i]!= '\0'; i++) {
        if (isalpha(msg[i])) {
            msg[i] = ((msg[i] - 'a' + key[i % strlen(key)]) % 26) + 'a';
        }
    }
}

// Function to decrypt the given message using the given key
void decrypt(char* msg, char* key) {
    for (int i = 0; msg[i]!= '\0'; i++) {
        if (isalpha(msg[i])) {
            msg[i] = ((msg[i] - 'a' - key[i % strlen(key)]) % 26) + 'a';
        }
    }
}

int main() {
    char msg[MAX_MSG_SIZE];
    char key[MAX_KEY_SIZE];

    // Get message from user
    printf("Enter message to encrypt: ");
    fgets(msg, MAX_MSG_SIZE, stdin);
    msg[strcspn(msg, "\n")] = '\0';

    // Generate random key
    generate_key(key, strlen(msg));

    // Encrypt message
    encrypt(msg, key);
    printf("Encrypted message: %s\n", msg);

    // Decrypt message
    decrypt(msg, key);
    printf("Decrypted message: %s\n", msg);

    return 0;
}