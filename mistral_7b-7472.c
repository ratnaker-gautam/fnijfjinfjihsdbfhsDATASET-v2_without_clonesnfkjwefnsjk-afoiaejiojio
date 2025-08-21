//MISTRAL-7B DATASET v1.0 Category: Alien Language Translator ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define ALIEN_ALPHABET_SIZE 26

typedef struct {
    char symbol;
    int index;
} AlienSymbol;

AlienSymbol alien_alphabet[ALIEN_ALPHABET_SIZE];

void alien_encode(void) {
    int i, j;
    char temp;

    // Set up alien alphabet with random symbols
    for (i = 0; i < ALIEN_ALPHABET_SIZE; i++) {
        alien_alphabet[i].symbol = 'A' + rand() % 26;
        alien_alphabet[i].index = i;
    }

    // Shuffle alien alphabet
    for (i = 0; i < ALIEN_ALPHABET_SIZE - 1; i++) {
        j = rand() % (ALIEN_ALPHABET_SIZE - i) + i;
        temp = alien_alphabet[i].symbol;
        alien_alphabet[i].symbol = alien_alphabet[j].symbol;
        alien_alphabet[j].symbol = temp;
    }
}

int main(void) {
    char input[100];
    char output[100];
    int i;

    // Initialize alien alphabet randomly
    srand(time(NULL));
    alien_encode();

    // Get input string from user
    printf("Enter English string to translate: ");
    fgets(input, sizeof(input), stdin);
    input[strcspn(input, "\n")] = '\0';

    // Translate English input to Alien output
    for (i = 0; i < strlen(input); i++) {
        if (isalpha(input[i])) {
            for (int j = 0; j < ALIEN_ALPHABET_SIZE; j++) {
                if (tolower(input[i]) == alien_alphabet[j].symbol) {
                    output[i] = alien_alphabet[j].index + '0';
                    break;
                }
            }
        } else {
            output[i] = input[i];
        }
    }

    // Print Alien output
    printf("Alien translation: %s\n", output);

    return 0;
}