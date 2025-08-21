//MISTRAL-7B DATASET v1.0 Category: File Encyptor ; Style: calm
/*
 * File Encryptor Program in C
 * This program encrypts a file using a simple Caesar Cipher with a key of 3.
 *
 * Compile with: gcc encryptor.c -o encryptor
 * Usage: ./encryptor input.txt output.txt
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CHAR 256

void encrypt(char *input, char *output, int key) {
    int i;
    for (i = 0; input[i] != '\0'; i++) {
        if (input[i] >= 'A' && input[i] <= 'Z') {
            output[i] = ((input[i] - 'A' + key) % 26) + 'A';
        } else if (input[i] >= 'a' && input[i] <= 'z') {
            output[i] = ((input[i] - 'a' + key) % 26) + 'a';
        } else {
            output[i] = input[i];
        }
    }
    output[i] = '\0';
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        printf("Usage: %s input.txt output.txt\n", argv[0]);
        exit(1);
    }

    FILE *inputFile = fopen(argv[1], "r");
    if (inputFile == NULL) {
        perror("Error opening input file");
        exit(1);
    }

    FILE *outputFile = fopen(argv[2], "w");
    if (outputFile == NULL) {
        perror("Error opening output file");
        fclose(inputFile);
        exit(1);
    }

    char input[MAX_CHAR], output[MAX_CHAR];
    int key = 3;

    while (fgets(input, MAX_CHAR, inputFile) != NULL) {
        encrypt(input, output, key);
        fputs(output, outputFile);
    }

    fclose(inputFile);
    fclose(outputFile);

    printf("File encrypted successfully.\n");

    return 0;
}