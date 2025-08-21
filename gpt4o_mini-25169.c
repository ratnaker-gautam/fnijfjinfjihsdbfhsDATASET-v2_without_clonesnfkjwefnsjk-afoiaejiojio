//GPT-4o-mini DATASET v1.0 Category: Recursive ; Style: Claude Shannon
#include <stdio.h>
#include <string.h>

#define MAX_LENGTH 100

// Function prototypes
void encode(char *message, int length);
void decode(char *message, int length);
int transmit(char *message, int index, int length);

int main() {
    char message[MAX_LENGTH];
    
    printf("Welcome to the Recursive Information Transmission Simulator!\n");
    printf("Enter a message to be transmitted (max 99 characters): ");
    fgets(message, MAX_LENGTH, stdin);
    message[strcspn(message, "\n")] = 0; // Remove the newline character

    int length = strlen(message);
    printf("Original Message: %s\n", message);
    
    // Encoding the message
    encode(message, length);
    printf("Encoded Message: %s\n", message);
    
    // Decoding the message
    decode(message, length);
    printf("Decoded Message: %s\n", message);

    return 0;
}

// Function to encode the message by shifting characters
void encode(char *message, int length) {
    if (length <= 0) return;
    
    // Recursive call to encode
    encode(message, length - 1);

    // Shift character to encode
    message[length - 1] += 1; // Simple Caesar cipher
}

// Function to decode the message by shifting characters back
void decode(char *message, int length) {
    if (length <= 0) return;

    // Recursive call to decode
    decode(message, length - 1);

    // Shift character back to decode
    message[length - 1] -= 1; // Reverse of the encoding
}

// Function that simulates transmission with noise
int transmit(char *message, int index, int length) {
    if (index >= length) {
        return 0; 
    }

    // Simulate noise by altering the character randomly
    if (rand() % 10 < 2) { // Introduce noise with a 20% chance
        message[index] += rand() % 3; // Randomly change character
    }

    // Transmit next character recursively
    return 1 + transmit(message, index + 1, length);
}