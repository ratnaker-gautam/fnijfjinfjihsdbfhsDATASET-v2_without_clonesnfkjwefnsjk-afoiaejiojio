//Falcon2-11B DATASET v1.0 Category: Encryption ; Style: cheerful
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define ALPHABET_SIZE 26
#define ENCRYPTION_KEY 13

int main() {
    char input[100], output[100];
    int i, j;

    // Get input string from user
    printf("Enter a string to encrypt: ");
    fgets(input, 100, stdin);

    // Remove trailing newline
    input[strcspn(input, "\n")] = '\0';

    // Convert input string to lowercase
    for (i = 0; input[i]; i++)
        input[i] = tolower(input[i]);

    // Generate encryption key
    for (i = 0; i < ALPHABET_SIZE; i++)
        for (j = 0; j < ALPHABET_SIZE; j++)
            if (i!= j)
                if (i + ENCRYPTION_KEY >= 0 && i + ENCRYPTION_KEY < ALPHABET_SIZE &&
                    j + ENCRYPTION_KEY >= 0 && j + ENCRYPTION_KEY < ALPHABET_SIZE) {
                    int temp = input[i];
                    input[i] = input[j];
                    input[j] = temp;
                }

    // Encrypt input string
    for (i = 0; input[i]; i++) {
        if (isalpha(input[i])) {
            int num = input[i] - 'a';
            if (num >= 0 && num < ALPHABET_SIZE) {
                output[i] = (num + ENCRYPTION_KEY) % ALPHABET_SIZE + 'a';
            } else {
                output[i] = '*';
            }
        } else {
            output[i] = input[i];
        }
    }

    // Print encrypted string
    printf("Encrypted string: %s\n", output);

    return 0;
}