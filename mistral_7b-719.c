//MISTRAL-7B DATASET v1.0 Category: File Encyptor ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define KEY_SIZE 25
#define BLOCK_SIZE 5
#define ALPHABET_SIZE 26

// Function to generate a random key
void generate_key(char key[]) {
    int i;
    for (i = 0; i < KEY_SIZE; i++) {
        key[i] = rand() % ALPHABET_SIZE + 'A';
    }
}

// Function to perform substitution encryption
char encrypt_char_substitution(char plaintext, char key[]) {
    int index = plaintext - 'A';
    char ciphertext = key[(index + rotate_left(index, 3)) % KEY_SIZE];
    return ciphertext;
}

// Function to perform transposition encryption
void encrypt_block_transposition(char plaintext[], char ciphertext[], int start, int end) {
    int i, j;
    char temp;
    for (i = start; i < end; i++) {
        j = i % BLOCK_SIZE;
        while (plaintext[i] != plaintext[start + j]) {
            j = (j + 1) % BLOCK_SIZE;
        }
        temp = plaintext[i];
        plaintext[i] = plaintext[start + j];
        plaintext[start + j] = temp;
    }

    for (i = 0; i < BLOCK_SIZE; i++) {
        ciphertext[i] = plaintext[start + i];
    }
}

// Function to rotate a number left by a given number of positions
int rotate_left(int number, int positions) {
    int mask = (1 << positions) - 1;
    int result = number << positions;
    return (number & mask) | (result >> (32 - positions));
}

// Function to encrypt a file
void encrypt_file(char *input_file, char *output_file, char *key) {
    FILE *input, *output;
    char plaintext[BLOCK_SIZE];
    char ciphertext[BLOCK_SIZE];
    char temp_key[KEY_SIZE];

    generate_key(temp_key);
    strcpy(key, temp_key);

    input = fopen(input_file, "rb");
    output = fopen(output_file, "wb");

    if (input == NULL || output == NULL) {
        printf("Error opening file\n");
        exit(1);
    }

    while (fgets(plaintext, sizeof(plaintext), input) != NULL) {
        for (int i = 0; i < strlen(plaintext); i += BLOCK_SIZE) {
            for (int j = 0; j < BLOCK_SIZE; j++) {
                ciphertext[j] = encrypt_char_substitution(plaintext[i + j], key);
            }
            encrypt_block_transposition(plaintext + i, ciphertext, i, i + BLOCK_SIZE);
            for (int j = 0; j < BLOCK_SIZE; j++) {
                plaintext[i + j] = ciphertext[j];
            }
        }
        fputs(plaintext, output);
    }

    fclose(input);
    fclose(output);
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        printf("Usage: %s <input_file> <output_file>\n", argv[0]);
        return 1;
    }

    srand(time(NULL));
    encrypt_file(argv[1], argv[2], "secret_key");

    return 0;
}