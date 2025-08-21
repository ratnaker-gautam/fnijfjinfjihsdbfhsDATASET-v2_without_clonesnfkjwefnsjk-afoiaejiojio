//Falcon-180B DATASET v1.0 Category: Modern Encryption ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_KEY_SIZE 16
#define MAX_PLAINTEXT_SIZE 1024
#define MAX_CIPHERTEXT_SIZE (MAX_PLAINTEXT_SIZE + 16)

// Function to generate a random key of specified size
void generate_key(unsigned char* key, int key_size) {
    srand(time(NULL));
    for (int i = 0; i < key_size; i++) {
        key[i] = rand() % 256;
    }
}

// Function to encrypt plaintext using XOR cipher with key
void encrypt(unsigned char* plaintext, unsigned char* key, unsigned char* ciphertext) {
    for (int i = 0; i < strlen((char*)plaintext); i++) {
        ciphertext[i] = plaintext[i] ^ key[i % MAX_KEY_SIZE];
    }
    ciphertext[strlen((char*)plaintext)] = '\0';
}

// Function to decrypt ciphertext using XOR cipher with key
void decrypt(unsigned char* ciphertext, unsigned char* key, unsigned char* plaintext) {
    for (int i = 0; i < strlen((char*)ciphertext); i++) {
        plaintext[i] = ciphertext[i] ^ key[i % MAX_KEY_SIZE];
    }
    plaintext[strlen((char*)ciphertext)] = '\0';
}

int main() {
    // Generate a random key
    unsigned char key[MAX_KEY_SIZE] = {0};
    generate_key(key, MAX_KEY_SIZE);

    // Generate some plaintext
    unsigned char plaintext[MAX_PLAINTEXT_SIZE] = {0};
    const char* message = "Hello, world! ";
    strcpy((char*)plaintext, message);

    // Encrypt the plaintext
    unsigned char ciphertext[MAX_CIPHERTEXT_SIZE] = {0};
    encrypt(plaintext, key, ciphertext);

    // Decrypt the ciphertext
    unsigned char decrypted_text[MAX_PLAINTEXT_SIZE] = {0};
    decrypt(ciphertext, key, decrypted_text);

    // Print the results
    printf("Plaintext: %s\n", (char*)plaintext);
    printf("Ciphertext: %s\n", (char*)ciphertext);
    printf("Decrypted text: %s\n", (char*)decrypted_text);

    return 0;
}