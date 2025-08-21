//Falcon-180B DATASET v1.0 Category: Modern Encryption ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <ctype.h>
#include <math.h>
#include <stdbool.h>

#define MAX_KEY_SIZE 256
#define MAX_INPUT_SIZE 1024
#define MAX_OUTPUT_SIZE 1024

// Function prototypes
void generate_key(char key[], int key_size);
void encrypt(char input[], char key[], char output[], int key_size);
void decrypt(char input[], char key[], char output[], int key_size);

int main() {
    char input[MAX_INPUT_SIZE], key[MAX_KEY_SIZE], output[MAX_OUTPUT_SIZE];
    int input_size, key_size, output_size;

    // Get input from user
    printf("Enter message to encrypt: ");
    fgets(input, MAX_INPUT_SIZE, stdin);
    input_size = strlen(input);

    // Generate key
    generate_key(key, MAX_KEY_SIZE);

    // Encrypt message
    encrypt(input, key, output, MAX_KEY_SIZE);

    // Print encrypted message
    printf("Encrypted message: %s\n", output);

    // Decrypt message
    decrypt(output, key, input, MAX_KEY_SIZE);

    // Print decrypted message
    printf("Decrypted message: %s\n", input);

    return 0;
}

void generate_key(char key[], int key_size) {
    int i, j;
    char charset[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789!@#$%^&*()_+-=[]{}|;:,.<>/?~";
    for (i = 0; i < key_size; i++) {
        key[i] = charset[rand() % strlen(charset)];
    }
}

void encrypt(char input[], char key[], char output[], int key_size) {
    int i, j;
    for (i = 0, j = 0; i < strlen(input); i++) {
        output[j++] = toupper(input[i]) ^ key[i % key_size];
    }
    output[j] = '\0';
}

void decrypt(char input[], char key[], char output[], int key_size) {
    int i, j;
    for (i = 0, j = 0; i < strlen(input); i++) {
        output[j++] = toupper(input[i]) ^ key[i % key_size];
    }
    output[j] = '\0';
}