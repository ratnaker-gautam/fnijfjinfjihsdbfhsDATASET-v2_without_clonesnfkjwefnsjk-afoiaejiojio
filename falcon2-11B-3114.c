//Falcon2-11B DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>

#define mod (int)pow(10, 9) + 7

// Function to generate a public-private key pair
void generateKeys(int *privateKey, int *publicKey) {
    // Generate private key
    srand(time(0));
    *privateKey = (int)pow(2, rand() % (mod - 1)) % mod;

    // Generate public key
    int n = *privateKey * (*privateKey);
    int publicKeyInt = mod - (int)pow(2, n % (mod - 1)) % mod;
    *publicKey = publicKeyInt;
}

// Function to encrypt a message
void encrypt(int publicKey, char *message, char *ciphertext) {
    int ciphertextInt = 0;

    for (int i = 0; message[i]!= '\0'; i++) {
        ciphertextInt = (int)pow(publicKey, (int)message[i] - 'a' + 1) % mod;
        ciphertext[i] = (char)ciphertextInt;
    }
}

// Function to decrypt a message
void decrypt(int privateKey, char *ciphertext, char *message) {
    int messageInt = 0;

    for (int i = 0; ciphertext[i]!= '\0'; i++) {
        messageInt = (int)pow(privateKey, (int)ciphertext[i] - 'a' + 1) % mod;
        message[i] = (char)messageInt;
    }
}

int main() {
    int privateKey, publicKey;
    char message[] = "HELLO WORLD";
    char ciphertext[strlen(message)];

    generateKeys(&privateKey, &publicKey);

    encrypt(publicKey, message, ciphertext);

    printf("Message: %s\n", message);
    printf("Ciphertext: %s\n", ciphertext);

    decrypt(privateKey, ciphertext, message);

    printf("Decrypted Message: %s\n", message);

    return 0;
}