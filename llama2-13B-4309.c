//LLAMA2-13B DATASET v1.0 Category: Log analysis ; Style: genius
#include <stdio.h>
#include <string.h>
#include <math.h>

#define VOWEL_SET "aeiouy"
#define CONSONANT_SET "bcdfghjklmnprstwxyz"
#define SPECIAL_SET "!@#$%^&*()_-+"

int main() {
    char str[100];
    int vowels, consonants, specials;

    // Ask the user for an input string
    printf("Enter a string: ");
    fgets(str, 100, stdin);

    // Tokenize the input string into individual characters
    char *token = strtok(str, " ");

    // Keep track of the number of vowels, consonants, and specials
    vowels = 0;
    consonants = 0;
    specials = 0;

    // Loop through each token
    while (token != NULL) {
        // Check if the current token is a vowel
        if (strchr(VOWEL_SET, *token)) {
            vowels++;
        }

        // Check if the current token is a consonant
        else if (strchr(CONSONANT_SET, *token)) {
            consonants++;
        }

        // Check if the current token is a special character
        else if (strchr(SPECIAL_SET, *token)) {
            specials++;
        }

        // Move on to the next token
        token = strtok(NULL, " ");
    }

    // Print the analysis results
    printf("Vowels: %d (%f%% of total)\n", vowels, (float)vowels / (float)strlen(str) * 100);
    printf("Consonants: %d (%f%% of total)\n", consonants, (float)consonants / (float)strlen(str) * 100);
    printf("Specials: %d (%f%% of total)\n", specials, (float)specials / (float)strlen(str) * 100);

    return 0;
}