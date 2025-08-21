//Falcon2-11B DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: light-weight
#include <stdio.h>
#include <string.h>

// Function to generate a public key
void generatePublicKey(char *key, int keySize) {
    for (int i = 0; i < keySize; i++) {
        key[i] = (char) (rand() % 26 + 'a');
    }
}

// Function to encrypt a message using a public key
void encrypt(char *message, char *publicKey, int keySize) {
    int messageLength = strlen(message);
    int i, j, k;
    char encryptedMessage[messageLength];

    // Encryption loop
    for (i = 0; i < messageLength; i++) {
        for (j = 0; j < keySize; j++) {
            k = (int) publicKey[j] - 'a';
            encryptedMessage[i] = (char) (((int) encryptedMessage[i] + k) % 26) + 'a';
        }
    }

    // Print the encrypted message
    printf("Encrypted message: %s\n", encryptedMessage);
}

// Function to decrypt an encrypted message using a public key
void decrypt(char *encryptedMessage, char *publicKey, int keySize) {
    int messageLength = strlen(encryptedMessage);
    int i, j, k;
    char decryptedMessage[messageLength];

    // Decryption loop
    for (i = 0; i < messageLength; i++) {
        for (j = 0; j < keySize; j++) {
            k = (int) publicKey[j] - 'a';
            decryptedMessage[i] = (char) (((int) decryptedMessage[i] - k) % 26) + 'a';
        }
    }

    // Print the decrypted message
    printf("Decrypted message: %s\n", decryptedMessage);
}

int main() {
    char publicKey[100], encryptedMessage[100], decryptedMessage[100];
    int keySize = 50;

    generatePublicKey(publicKey, keySize);
    encrypt(encryptedMessage, publicKey, keySize);
    decrypt(encryptedMessage, publicKey, keySize);

    return 0;
}