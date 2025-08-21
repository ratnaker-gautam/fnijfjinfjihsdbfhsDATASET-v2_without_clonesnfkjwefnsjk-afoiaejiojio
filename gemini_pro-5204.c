//GEMINI-pro DATASET v1.0 Category: Cryptography Implementation ; Style: retro
// -----------------------------------------------------------------------------
// RETRO C CRYPTOGRAPHY IMPLEMENtATION

// by Dr. Byte (c) 1984

// -----------------------------------------------------------------------------

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// -----------------------------------------------------------------------------

// Substituion cipher (Affine cipher)

void affine_encrypt(char *plaintext, char *ciphertext, int key_a, int key_b) {
    int len = strlen(plaintext);
    for (int i = 0; i < len; i++) {
        ciphertext[i] = ((plaintext[i] - 'A') * key_a + key_b) % 26 + 'A';
    }
}

void affine_decrypt(char *ciphertext, char *plaintext, int key_a, int key_b) {
    int len = strlen(ciphertext);
    int inv_key_a = 0;
    for (int i = 0; i < 26; i++) {
        if ((key_a * i) % 26 == 1) {
            inv_key_a = i;
            break;
        }
    }
    for (int i = 0; i < len; i++) {
        plaintext[i] = ((ciphertext[i] - 'A') * inv_key_a - key_b) % 26 + 'A';
    }
}

// -----------------------------------------------------------------------------

// Transposition cipher (Rail fence cipher)

void railfence_encrypt(char *plaintext, char *ciphertext, int num_rails) {
    int len = strlen(plaintext);
    int num_cols = (len + num_rails - 1) / num_rails;
    char railfence[num_rails][num_cols];
    memset(railfence, 0, sizeof(railfence));
    int row = 0, col = 0, dir = 1;
    for (int i = 0; i < len; i++) {
        railfence[row][col] = plaintext[i];
        if (row == 0) {
            dir = 1;
        } else if (row == num_rails - 1) {
            dir = -1;
        }
        row += dir;
        col++;
    }
    int k = 0;
    for (int i = 0; i < num_rails; i++) {
        for (int j = 0; j < num_cols; j++) {
            ciphertext[k++] = railfence[i][j];
        }
    }
}

void railfence_decrypt(char *ciphertext, char *plaintext, int num_rails) {
    int len = strlen(ciphertext);
    int num_cols = (len + num_rails - 1) / num_rails;
    char railfence[num_rails][num_cols];
    memset(railfence, 0, sizeof(railfence));
    int row = 0, col = 0, dir = 1;
    for (int i = 0; i < len; i++) {
        railfence[row][col] = '*';
        if (row == 0) {
            dir = 1;
        } else if (row == num_rails - 1) {
            dir = -1;
        }
        row += dir;
        col++;
    }
    int k = 0;
    for (int i = 0; i < num_rails; i++) {
        for (int j = 0; j < num_cols; j++) {
            if (railfence[i][j] == '*') {
                railfence[i][j] = ciphertext[k++];
            }
        }
    }
    row = 0;
    col = 0;
    dir = 1;
    for (int i = 0; i < len; i++) {
        plaintext[i] = railfence[row][col];
        if (row == 0) {
            dir = 1;
        } else if (row == num_rails - 1) {
            dir = -1;
        }
        row += dir;
        col++;
    }
}

// -----------------------------------------------------------------------------

// Main program

int main(int argc, char *argv[]) {
    if (argc < 5) {
        printf("Usage: %s <plaintext> <ciphertext> <encrypt/decrypt> <cipher>\n", argv[0]);
        printf("Ciphers: affine, railfence\n");
        return EXIT_FAILURE;
    }

    char *plaintext = argv[1];
    char *ciphertext = argv[2];
    char *mode = argv[3];
    char *cipher = argv[4];

    if (strcmp(mode, "encrypt") == 0) {
        if (strcmp(cipher, "affine") == 0) {
            int key_a = 7;
            int key_b = 3;
            affine_encrypt(plaintext, ciphertext, key_a, key_b);
        } else if (strcmp(cipher, "railfence") == 0) {
            int num_rails = 3;
            railfence_encrypt(plaintext, ciphertext, num_rails);
        } else {
            printf("Invalid cipher type: %s\n", cipher);
            return EXIT_FAILURE;
        }
    } else if (strcmp(mode, "decrypt") == 0) {
        if (strcmp(cipher, "affine") == 0) {
            int key_a = 7;
            int key_b = 3;
            affine_decrypt(ciphertext, plaintext, key_a, key_b);
        } else if (strcmp(cipher, "railfence") == 0) {
            int num_rails = 3;
            railfence_decrypt(ciphertext, plaintext, num_rails);
        } else {
            printf("Invalid cipher type: %s\n", cipher);
            return EXIT_FAILURE;
        }
    } else {
        printf("Invalid mode: %s\n", mode);
        return EXIT_FAILURE;
    }

    printf("%s\n", ciphertext);

    return EXIT_SUCCESS;
}