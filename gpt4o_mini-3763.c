//GPT-4o-mini DATASET v1.0 Category: Modern Encryption ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>

#define MAX_TEXT_SIZE 1024
#define KEY_SIZE 16  // AES-128 bit key size

// Generate a random key
void generate_random_key(unsigned char* key, int size) {
    for(int i = 0; i < size; i++) {
        key[i] = rand() % 256; // Random byte
    }
}

// Simple XOR encryption function
void xor_encrypt_decrypt(const unsigned char* input, unsigned char* output, const unsigned char* key, size_t input_length) {
    for (size_t i = 0; i < input_length; i++) {
        output[i] = input[i] ^ key[i % KEY_SIZE]; // Xoring with the key
    }
}

// Function to read input from user
void read_input(char* buffer, size_t size) {
    printf("Enter text to encrypt (max %zu characters): ", size - 1);
    if (fgets(buffer, size, stdin) != NULL) {
        size_t len = strlen(buffer);
        if (len > 0 && buffer[len - 1] == '\n') {
            buffer[len - 1] = '\0'; // Remove newline character
        }
    }
}

// Function to print data in hex
void print_hex(const unsigned char *data, size_t length) {
    for (size_t i = 0; i < length; i++) {
        printf("%02x", data[i]); // Print in hex
    }
    printf("\n");
}

int main() {
    // Seed random number generator
    srand((unsigned)time(NULL));

    unsigned char key[KEY_SIZE];
    generate_random_key(key, KEY_SIZE); // Generate a random key

    char input[MAX_TEXT_SIZE]; // Input buffer
    unsigned char encrypted[MAX_TEXT_SIZE]; // Encrypted buffer
    unsigned char decrypted[MAX_TEXT_SIZE]; // Decrypted buffer

    read_input(input, sizeof(input)); // Read user input

    // Encrypting the input
    size_t input_length = strlen(input);
    xor_encrypt_decrypt((const unsigned char*)input, encrypted, key, input_length);
    printf("Encrypted data (hex): ");
    print_hex(encrypted, input_length);

    // Decrypting the data back
    xor_encrypt_decrypt(encrypted, decrypted, key, input_length);
    decrypted[input_length] = '\0'; // Null-terminate the decrypted string

    printf("Decrypted text: %s\n", decrypted);

    printf("Random key (hex): ");
    print_hex(key, KEY_SIZE);

    return 0;
}