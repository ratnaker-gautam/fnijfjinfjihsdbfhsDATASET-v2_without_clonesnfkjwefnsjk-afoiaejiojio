//Falcon-180B DATASET v1.0 Category: Modern Encryption ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 100

// Function to generate a random string of a given size
char *generateRandomString(int size) {
    char *result = (char *) malloc(size * sizeof(char));
    if (result == NULL) {
        printf("Error: Memory could not be allocated.\n");
        exit(1);
    }
    srand(time(NULL));
    for (int i = 0; i < size; i++) {
        result[i] = rand() % 26 + 'a';
    }
    result[size] = '\0';
    return result;
}

// Function to encrypt a string using a key
char *encrypt(char *plaintext, char *key) {
    int plaintext_length = strlen(plaintext);
    int key_length = strlen(key);
    char *result = (char *) malloc((plaintext_length + 1) * sizeof(char));
    if (result == NULL) {
        printf("Error: Memory could not be allocated.\n");
        exit(1);
    }
    int key_index = 0;
    for (int i = 0; i < plaintext_length; i++) {
        result[i] = plaintext[i] ^ key[key_index];
        key_index = (key_index + 1) % key_length;
    }
    result[plaintext_length] = '\0';
    return result;
}

// Function to decrypt an encrypted string using a key
char *decrypt(char *ciphertext, char *key) {
    int ciphertext_length = strlen(ciphertext);
    int key_length = strlen(key);
    char *result = (char *) malloc((ciphertext_length + 1) * sizeof(char));
    if (result == NULL) {
        printf("Error: Memory could not be allocated.\n");
        exit(1);
    }
    int key_index = 0;
    for (int i = 0; i < ciphertext_length; i++) {
        result[i] = ciphertext[i] ^ key[key_index];
        key_index = (key_index + 1) % key_length;
    }
    result[ciphertext_length] = '\0';
    return result;
}

int main() {
    char *plaintext = generateRandomString(SIZE);
    char *key = generateRandomString(SIZE);
    char *ciphertext = encrypt(plaintext, key);
    char *decrypted_text = decrypt(ciphertext, key);
    printf("Plaintext: %s\n", plaintext);
    printf("Encrypted text: %s\n", ciphertext);
    printf("Decrypted text: %s\n", decrypted_text);
    return 0;
}