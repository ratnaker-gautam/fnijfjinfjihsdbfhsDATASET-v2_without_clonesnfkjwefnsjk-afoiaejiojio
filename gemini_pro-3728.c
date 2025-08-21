//GEMINI-pro DATASET v1.0 Category: Modern Encryption ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <stdbool.h>
#include <time.h>

// paranoia is the heart of a good encryption
#define PARANOIA 10
#define SALT_SIZE 32

// caution: this is not a strong encryption method
// only use it for fun or non-critical purposes
uint64_t obfuscate(uint64_t value) {
    uint64_t result = 0;
    for (int i = 0; i < PARANOIA; i++) {
        // bitwise XOR with a random number
        result ^= rand() % UINT64_MAX;
        // circular shift to the left
        result = (result << 5) | (result >> (64 - 5));
        // rotate bits using a random number
        result = (result << (rand() % 64)) | (result >> (64 - (rand() % 64)));
    }
    return result;
}

// generates a random salt of the given size
void generate_salt(uint8_t *salt, size_t size) {
    for (size_t i = 0; i < size; i++) {
        salt[i] = rand() % 256;
    }
}

// encrypts a string using the given salt
char *encrypt(const char *plaintext, const uint8_t *salt) {
    // allocate memory for the ciphertext
    char *ciphertext = malloc(strlen(plaintext) + SALT_SIZE + 1);
    if (ciphertext == NULL) {
        return NULL;
    }

    // copy the salt to the beginning of the ciphertext
    memcpy(ciphertext, salt, SALT_SIZE);

    // encrypt each character of the plaintext
    size_t index = SALT_SIZE;
    while (*plaintext != '\0') {
        ciphertext[index++] = obfuscate((uint64_t) *plaintext++) ^ salt[index % SALT_SIZE];
    }

    // null-terminate the ciphertext
    ciphertext[index] = '\0';

    // return the ciphertext
    return ciphertext;
}

// decrypts a string using the given salt
char *decrypt(const char *ciphertext, const uint8_t *salt) {
    // allocate memory for the plaintext
    char *plaintext = malloc(strlen(ciphertext) - SALT_SIZE + 1);
    if (plaintext == NULL) {
        return NULL;
    }

    // decrypt each character of the ciphertext
    size_t index = SALT_SIZE;
    while (*ciphertext != '\0') {
        plaintext[index - SALT_SIZE] = (char) (obfuscate((uint64_t) ciphertext[index++]) ^ salt[index % SALT_SIZE]);
    }

    // null-terminate the plaintext
    plaintext[index - SALT_SIZE] = '\0';

    // return the plaintext
    return plaintext;
}

int main() {
    // seed the random number generator
    srand(time(NULL));

    // generate a random salt
    uint8_t salt[SALT_SIZE];
    generate_salt(salt, SALT_SIZE);

    // get the plaintext from the user
    char plaintext[1024];
    printf("Enter the plaintext: ");
    fgets(plaintext, sizeof(plaintext), stdin);

    // encrypt the plaintext
    char *ciphertext = encrypt(plaintext, salt);
    if (ciphertext == NULL) {
        printf("Could not allocate memory for the ciphertext.\n");
        return 1;
    }

    // print the ciphertext
    printf("Encrypted ciphertext: ");
    for (size_t i = 0; i < strlen(ciphertext); i++) {
        printf("%02X", (unsigned char) ciphertext[i]);
    }
    printf("\n");

    // decrypt the ciphertext
    char *decrypted_plaintext = decrypt(ciphertext, salt);
    if (decrypted_plaintext == NULL) {
        printf("Could not allocate memory for the decrypted plaintext.\n");
        return 1;
    }

    // print the decrypted plaintext
    printf("Decrypted plaintext: %s\n", decrypted_plaintext);

    // free the memory
    free(ciphertext);
    free(decrypted_plaintext);

    return 0;
}