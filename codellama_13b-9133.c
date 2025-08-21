//Code Llama-13B DATASET v1.0 Category: Text processing ; Style: surrealist
/// Surrealist Text Processing Program
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

int main() {
    char input[100];
    char output[100];
    char temp[100];

    // Get user input
    printf("Enter a line of text: ");
    fgets(input, 100, stdin);

    // Convert all letters to uppercase
    for (int i = 0; i < strlen(input); i++) {
        if (input[i] >= 'a' && input[i] <= 'z') {
            input[i] = input[i] - 32;
        }
    }

    // Reverse the string
    for (int i = strlen(input) - 1; i >= 0; i--) {
        temp[strlen(input) - 1 - i] = input[i];
    }

    // Replace all vowels with the corresponding consonant
    for (int i = 0; i < strlen(input); i++) {
        if (input[i] == 'A' || input[i] == 'E' || input[i] == 'I' || input[i] == 'O' || input[i] == 'U') {
            if (input[i] == 'A') {
                temp[i] = 'B';
            } else if (input[i] == 'E') {
                temp[i] = 'F';
            } else if (input[i] == 'I') {
                temp[i] = 'J';
            } else if (input[i] == 'O') {
                temp[i] = 'K';
            } else if (input[i] == 'U') {
                temp[i] = 'V';
            }
        }
    }

    // Replace all consonants with the corresponding vowel
    for (int i = 0; i < strlen(input); i++) {
        if (input[i] == 'B' || input[i] == 'F' || input[i] == 'J' || input[i] == 'K' || input[i] == 'V') {
            if (input[i] == 'B') {
                temp[i] = 'A';
            } else if (input[i] == 'F') {
                temp[i] = 'E';
            } else if (input[i] == 'J') {
                temp[i] = 'I';
            } else if (input[i] == 'K') {
                temp[i] = 'O';
            } else if (input[i] == 'V') {
                temp[i] = 'U';
            }
        }
    }

    // Print the surrealist text
    printf("Surrealist Text: ");
    printf("%s\n", temp);

    return 0;
}