//GPT-4o-mini DATASET v1.0 Category: String manipulation ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LEN 256
#define NOISE_PROBABILITY 0.2

void encode_message(const char *input, char *encoded) {
    int len = strlen(input);
    for (int i = 0; i < len; i++) {
        // Shift each character to encode
        encoded[i] = input[i] + 1; 
    }
    encoded[len] = '\0'; // Null-terminate the encoded string
}

void introduce_noise(char *encoded) {
    int len = strlen(encoded);
    for (int i = 0; i < len; i++) {
        // Introduce random noise based on defined probability
        if ((rand() / (float)RAND_MAX) < NOISE_PROBABILITY) {
            // Flip the character
            encoded[i] ^= 0xFF; // Invert the bits (simple noise)
        }
    }
}

void decode_message(const char *encoded, char *decoded) {
    int len = strlen(encoded);
    for (int i = 0; i < len; i++) {
        // Shift back each character to decode
        decoded[i] = encoded[i] - 1; 
    }
    decoded[len] = '\0'; // Null-terminate the decoded string
}

int main(void) {
    srand(time(NULL)); // Seed random number generator for noise
    char message[MAX_LEN];
    char encoded[MAX_LEN];
    char decoded[MAX_LEN];

    printf("Enter a message (max %d characters): ", MAX_LEN - 1);
    fgets(message, MAX_LEN, stdin);
    
    // Remove newline character if present
    message[strcspn(message, "\n")] = '\0';
    
    printf("Original Message: \"%s\"\n", message);
    
    encode_message(message, encoded);
    printf("Encoded Message: \"%s\"\n", encoded);
    
    introduce_noise(encoded);
    printf("Encoded with Noise: \"%s\"\n", encoded);
    
    decode_message(encoded, decoded);
    printf("Decoded Message: \"%s\"\n", decoded);

    printf("Length of Original Message: %ld\n", strlen(message));
    printf("Length of Encoded Message: %ld\n", strlen(encoded));
    printf("Length of Decoded Message: %ld\n", strlen(decoded));

    return 0;
}