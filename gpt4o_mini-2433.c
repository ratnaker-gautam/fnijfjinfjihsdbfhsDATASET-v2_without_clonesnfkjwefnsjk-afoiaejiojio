//GPT-4o-mini DATASET v1.0 Category: Cryptography Implementation ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Function prototypes
void generateKey(int *key, int size);
void encryptMessage(const char *message, const int *key, int size, char *encryptedMessage);
void decryptMessage(const char *encryptedMessage, const int *key, int size, char *decryptedMessage);
void printMessage(const char *msg);

int main() {
    const char *message = "This is a secret message.";
    int keySize = 26; // Key size for alphabets
    int key[keySize];
    char encryptedMessage[100];
    char decryptedMessage[100];
    
    // Generate a key for encryption
    generateKey(key, keySize);
    
    // Print the original message
    printf("Original Message: ");
    printMessage(message);
    
    // Encrypt the message
    encryptMessage(message, key, keySize, encryptedMessage);
    printf("Encrypted Message: ");
    printMessage(encryptedMessage);
    
    // Decrypt the message
    decryptMessage(encryptedMessage, key, keySize, decryptedMessage);
    printf("Decrypted Message: ");
    printMessage(decryptedMessage);
    
    return 0;
}

// Generate a random key for encryption
void generateKey(int *key, int size) {
    srand(time(NULL));
    for (int i = 0; i < size; i++) {
        key[i] = rand() % size;
    }
}

// Encrypt the message using the generated key
void encryptMessage(const char *message, const int *key, int size, char *encryptedMessage) {
    for (int i = 0; i < strlen(message); i++) {
        if (message[i] >= 'a' && message[i] <= 'z') {
            encryptedMessage[i] = key[message[i] - 'a'] + 'a';
        } else if (message[i] >= 'A' && message[i] <= 'Z') {
            encryptedMessage[i] = key[message[i] - 'A'] + 'A';
        } else {
            encryptedMessage[i] = message[i]; // Non-alphabetic characters remain unchanged
        }
    }
    encryptedMessage[strlen(message)] = '\0'; // Null-terminate the string
}

// Decrypt the message using the key
void decryptMessage(const char *encryptedMessage, const int *key, int size, char *decryptedMessage) {
    int reverseKey[size];
    
    // Create a reverse key for decryption
    for (int i = 0; i < size; i++) {
        reverseKey[key[i]] = i;
    }
    
    for (int i = 0; i < strlen(encryptedMessage); i++) {
        if (encryptedMessage[i] >= 'a' && encryptedMessage[i] <= 'z') {
            decryptedMessage[i] = reverseKey[encryptedMessage[i] - 'a'] + 'a';
        } else if (encryptedMessage[i] >= 'A' && encryptedMessage[i] <= 'Z') {
            decryptedMessage[i] = reverseKey[encryptedMessage[i] - 'A'] + 'A';
        } else {
            decryptedMessage[i] = encryptedMessage[i]; // Non-alphabetic characters remain unchanged
        }
    }
    decryptedMessage[strlen(encryptedMessage)] = '\0'; // Null-terminate the string
}

// Print a message safely
void printMessage(const char *msg) {
    printf("%s\n", msg);
}