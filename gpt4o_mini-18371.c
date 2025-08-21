//GPT-4o-mini DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <time.h>

#define KEY_SIZE 128 // Simple key size for demonstration
#define MESSAGE_SIZE 256

typedef struct {
    uint8_t publicKey[KEY_SIZE];
    uint8_t privateKey[KEY_SIZE];
} KeyPair;

KeyPair generateKeyPair() {
    KeyPair kp;
    srand(time(0)); // Seed for randomness
    for (int i = 0; i < KEY_SIZE; i++) {
        kp.publicKey[i] = rand() % 256; // Generate random public key
        kp.privateKey[i] = rand() % 256; // Generate random private key
    }
    return kp;
}

uint8_t* encryptMessage(uint8_t* message, uint8_t* publicKey) {
    static uint8_t encryptedMessage[MESSAGE_SIZE];
    for (int i = 0; i < strlen((char*)message); i++) {
        encryptedMessage[i] = message[i] ^ publicKey[i % KEY_SIZE]; // Simple XOR encryption
    }
    encryptedMessage[strlen((char*)message)] = '\0'; // Null-terminate
    return encryptedMessage;
}

uint8_t* decryptMessage(uint8_t* encryptedMessage, uint8_t* privateKey) {
    static uint8_t decryptedMessage[MESSAGE_SIZE];
    for (int i = 0; i < strlen((char*)encryptedMessage); i++) {
        decryptedMessage[i] = encryptedMessage[i] ^ privateKey[i % KEY_SIZE]; // Simple XOR decryption
    }
    decryptedMessage[strlen((char*)encryptedMessage)] = '\0'; // Null-terminate
    return decryptedMessage;
}

void displayMessage(const char* title, uint8_t* message) {
    printf("%s: %s\n", title, message);
}

int main() {
    printf("Enter a message, dear lover, from fair Verona’s heart:\n");
    uint8_t message[MESSAGE_SIZE];
    fgets((char*)message, MESSAGE_SIZE, stdin);
    message[strcspn((char*)message, "\n")] = 0; // Remove newline

    KeyPair kp = generateKeyPair();

    printf("\nA pair of keys, forged in the shadows of love:\n");
    printf("Public Key: ");
    for (int i = 0; i < KEY_SIZE; i++) {
        printf("%02X", kp.publicKey[i]);
    }
    printf("\nPrivate Key: ");
    for (int i = 0; i < KEY_SIZE; i++) {
        printf("%02X", kp.privateKey[i]);
    }
    printf("\n");

    uint8_t* encryptedMessage = encryptMessage(message, kp.publicKey);
    displayMessage("Encrypted Message", encryptedMessage);

    uint8_t* decryptedMessage = decryptMessage(encryptedMessage, kp.privateKey);
    displayMessage("Decrypted Message", decryptedMessage);

    if (strcmp((char*)message, (char*)decryptedMessage) == 0) {
        printf("\nAs fate intertwines, love conquers all, secure in the heart!\n");
    } else {
        printf("\nAlas, we are not destined for harmonious union! A tragedy of ciphertext!\n");
    }

    return 0;
}