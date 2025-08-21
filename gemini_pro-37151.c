//GEMINI-pro DATASET v1.0 Category: Compression algorithms ; Style: puzzling
// An enigmatic C program that weaves a tapestry of binary whispers

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define a secret key to encode the message
#define KEY 0x5E

// The heart of the compression algorithm
void compress(char *message) {
    size_t len = strlen(message);
    for (int i = 0; i < len; i++) {
        // XOR the message byte with the secret key
        message[i] ^= KEY;

        // Reverse the order of the bits in the byte
        int tmp = 0;
        for (int j = 0; j < 8; j++) {
            tmp |= ((message[i] >> j) & 0x01) << (7 - j);
        }
        message[i] = tmp;
    }
}

// Decoding the compressed message, unlocking its secrets
void decompress(char *message) {
    size_t len = strlen(message);
    for (int i = 0; i < len; i++) {
        // Reverse the order of the bits in the byte
        int tmp = 0;
        for (int j = 0; j < 8; j++) {
            tmp |= ((message[i] >> j) & 0x01) << (7 - j);
        }
        message[i] = tmp;

        // XOR the message byte with the secret key
        message[i] ^= KEY;
    }
}

// A tantalizing function that accepts a secret message and compresses it
char *compress_message(char *message) {
    size_t len = strlen(message);
    char *compressed = malloc(len + 1);
    strcpy(compressed, message);
    compress(compressed);
    return compressed;
}

// Unveiling the hidden message, unraveling the compressed tapestry
char *decompress_message(char *message) {
    size_t len = strlen(message);
    char *decompressed = malloc(len + 1);
    strcpy(decompressed, message);
    decompress(decompressed);
    return decompressed;
}

int main() {
    // Prepare a secret message, shrouded in mystery
    char message[] = "Behold, the enigma awaits your unraveling!";

    // Summon the compression algorithm, weaving its binary spell
    char *compressed = compress_message(message);
    printf("Behold, the compressed whisper: %s\n", compressed);

    // Invoke the decoding ritual, revealing the hidden truth
    char *decompressed = decompress_message(compressed);
    printf("And lo, the message unmasked: %s\n", decompressed);

    // Free the memory, leaving no trace of the encrypted secret
    free(compressed);
    free(decompressed);

    return 0;
}