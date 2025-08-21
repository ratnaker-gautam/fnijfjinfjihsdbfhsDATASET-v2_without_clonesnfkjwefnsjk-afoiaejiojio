//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Define the alien language
#define ALIEN_LANGUAGE "ABCDEFGHIJKLMNOPQRSTUVWXYZABCDEFGHIJKLMNOPQRSTUVWXYZ1234567890!@#$%^&*()_+-=,.<>?/;:'\"[]\\{}|"

// Define the English language
#define ENGLISH_LANGUAGE "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ1234567890!@#$%^&*()_+-=,.<>?/;:'\"[]\\{}|"

// Define the translation table
char translation_table[256] = {0};

// Initialize the translation table
void init_translation_table() {
    int i, j;

    // Fill the translation table with random values
    for (i = 0; i < 256; i++) {
        translation_table[i] = ALIEN_LANGUAGE[i % strlen(ALIEN_LANGUAGE)];
    }

    // Shuffle the translation table
    for (i = 0; i < 256; i++) {
        j = rand() % 256;
        char temp = translation_table[i];
        translation_table[i] = translation_table[j];
        translation_table[j] = temp;
    }
}

// Translate a string from English to Alien or vice versa
void translate(char *input, char *output, int is_english_to_alien) {
    int i;

    for (i = 0; i < strlen(input); i++) {
        if (is_english_to_alien) {
            output[i] = translation_table[input[i]];
        } else {
            output[i] = input[i];
        }
    }

    output[strlen(input)] = '\0';
}

// Main function
int main() {
    char input[1000], output[1000];
    int is_english_to_alien;

    init_translation_table();

    // Get user input
    printf("Enter a string to translate: ");
    scanf("%s", input);

    // Get translation direction
    printf("Enter 1 to translate from English to Alien or 2 to translate from Alien to English: ");
    scanf("%d", &is_english_to_alien);

    // Translate the string
    translate(input, output, is_english_to_alien);

    // Print the result
    printf("\n%s\n", output);

    return 0;
}