//GPT-4o-mini DATASET v1.0 Category: Bitwise operations ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LEN 256

// Function to encrypt the message using XOR with a key
void encrypt(char *msg, char key) {
    for (int i = 0; msg[i] != '\0'; i++) {
        msg[i] = msg[i] ^ key; // XOR encryption
    }
}

// Function to decrypt the message using XOR with the same key
void decrypt(char *msg, char key) {
    encrypt(msg, key); // Decryption is same as encryption in XOR
}

// Function to perform a left bit shift
unsigned char leftShift(unsigned char byte, int positions) {
    return byte << positions;
}

// Function to perform a right bit shift
unsigned char rightShift(unsigned char byte, int positions) {
    return byte >> positions;
}

// Function to perform bitwise AND operation
unsigned char bitwiseAnd(unsigned char byte1, unsigned char byte2) {
    return byte1 & byte2;
}

// Function to perform bitwise OR operation
unsigned char bitwiseOr(unsigned char byte1, unsigned char byte2) {
    return byte1 | byte2;
}

// Function to perform bitwise XOR operation
unsigned char bitwiseXor(unsigned char byte1, unsigned char byte2) {
    return byte1 ^ byte2;
}

// Function to demonstrate the bitwise operations
void demonstrateBitwiseOperations(unsigned char byte1, unsigned char byte2) {
    printf("Demonstrating bitwise operations on: %u and %u\n", byte1, byte2);
    printf("Bitwise AND: %u\n", bitwiseAnd(byte1, byte2));
    printf("Bitwise OR: %u\n", bitwiseOr(byte1, byte2));
    printf("Bitwise XOR: %u\n", bitwiseXor(byte1, byte2));
    printf("Left shift first byte by 1: %u\n", leftShift(byte1, 1));
    printf("Right shift second byte by 1: %u\n", rightShift(byte2, 1));
}

// Main function demonstrating encryption and bitwise operations
int main() {
    char message[MAX_LEN];
    char key = 0xAA; // Simple key for XOR encryption
    unsigned char byte1 = 5, byte2 = 12;

    printf("Welcome to the Alien Communication System!\n");
    
    // Get a message to encrypt
    printf("Enter the message to encrypt: ");
    fgets(message, MAX_LEN, stdin);
    message[strcspn(message, "\n")] = '\0'; // Remove the newline character

    // Encrypt the message
    printf("Encrypting the message...\n");
    encrypt(message, key);
    
    // Show the encrypted message
    printf("Encrypted Message: ");
    for (int i = 0; message[i] != '\0'; i++) {
        printf("%02X ", (unsigned char)message[i]);
    }
    printf("\n");

    // Decrypt the message
    decrypt(message, key);
    printf("Decrypted Message: %s\n", message);

    // Demonstrate bitwise operations
    demonstrateBitwiseOperations(byte1, byte2);

    printf("Thank you for using the Alien Communication System. Goodbye!\n");
    return 0;
}