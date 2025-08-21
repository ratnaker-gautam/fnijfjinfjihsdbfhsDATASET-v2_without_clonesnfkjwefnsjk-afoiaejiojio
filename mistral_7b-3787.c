//MISTRAL-7B DATASET v1.0 Category: Cryptography Implementation ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define SIZE 26
#define KEY_SIZE 3

int main(int argc, char *argv[]) {
    if (argc != 3) {
        printf("Usage: %s <input_file> <output_file>\n", argv[0]);
        exit(1);
    }

    FILE *input_file = fopen(argv[1], "r");
    if (input_file == NULL) {
        perror("Error opening input file.");
        exit(1);
    }

    FILE *output_file = fopen(argv[2], "w");
    if (output_file == NULL) {
        perror("Error opening output file.");
        fclose(input_file);
        exit(1);
    }

    char key[KEY_SIZE][SIZE];
    for (int i = 0; i < KEY_SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            key[i][j] = 'A' + (i * SIZE + j) % SIZE;
        }
    }

    char plaintext[100];
    char ciphertext[100];

    bool finished = false;

    while (!finished) {
        fgets(plaintext, sizeof(plaintext), input_file);
        if (feof(input_file)) {
            finished = true;
        }

        for (int i = 0; plaintext[i] != '\0'; i++) {
            if (isalpha(plaintext[i])) {
                int shift = 0;
                for (int j = 0; j < KEY_SIZE; j++) {
                    if (isalpha(plaintext[i - (j + 1)]) || i == 0) {
                        shift = (key[j][(int)plaintext[i] - 'A'] - 'A') % SIZE;
                        break;
                    }
                }
                ciphertext[i] = (char)(((int)plaintext[i] + shift - 'A') % SIZE + 'A');
            } else {
                ciphertext[i] = plaintext[i];
            }
        }

        fputs(ciphertext, output_file);
    }

    fclose(input_file);
    fclose(output_file);

    return 0;
}