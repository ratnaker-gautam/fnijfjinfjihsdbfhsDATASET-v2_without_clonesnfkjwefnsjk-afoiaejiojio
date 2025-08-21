//LLAMA2-13B DATASET v1.0 Category: Modern Encryption ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define KEY 3
#define ROWS 10
#define COLS 10

// Function to encrypt a string using Caesar Cipher
void caesar_encrypt(char *str, int key) {
    int i, j;
    for (i = 0; i < strlen(str); i++) {
        j = (str[i] + key) % 26;
        str[i] = j + 'A';
    }
}

// Function to encrypt a string using Rail Fencing
void rail_fence_encrypt(char *str, int rows, int cols) {
    int i, j, k;
    for (i = 0; i < strlen(str); i++) {
        j = (i + rows) % rows;
        k = (i + cols) % cols;
        str[j * cols + k] = str[i];
    }
}

// Function to encrypt a string using XOR operation
void xor_encrypt(char *str, char key) {
    int i, j;
    for (i = 0; i < strlen(str); i++) {
        str[i] = str[i] ^ key;
    }
}

int main() {
    srand(time(NULL));
    char str[ROWS][COLS] = {{'A', 'B', 'C', 'D', 'E', 'F', 'G', 'H', 'I', 'J'}};
    char key = 'K';
    char encrypted_str[ROWS][COLS];

    // Encrypt the input string using Caesar Cipher
    caesar_encrypt(str, KEY);

    // Encrypt the input string using Rail Fencing
    rail_fence_encrypt(str, ROWS, COLS);

    // Encrypt the input string using XOR operation
    xor_encrypt(str, key);

    // Print the encrypted strings
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            printf("%c", encrypted_str[i][j]);
        }
        printf("\n");
    }

    return 0;
}