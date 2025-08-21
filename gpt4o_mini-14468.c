//GPT-4o-mini DATASET v1.0 Category: Alien Language Translator ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Function to check if a character is a vowel
int is_vowel(char c) {
    return (c == 'a' || c == 'e' || c == 'i' || c == 'o' || c == 'u' ||
            c == 'A' || c == 'E' || c == 'I' || c == 'O' || c == 'U');
}

// Function to get a random consonant character
char random_consonant() {
    char consonants[] = "bcdfghjklmnpqrstvwxyz";
    return consonants[rand() % (sizeof(consonants) - 1)];
}

// Function to translate a word to Alien Language
void translate_to_alien(const char *input, char *output) {
    int output_index = 0;
    output[output_index++] = 'Z';
    output[output_index++] = 'o';
    output[output_index++] = 'r';
    output[output_index++] = 'g';
    output[output_index++] = '-';
    
    for (int i = 0; input[i] != '\0'; i++) {
        char current_char = input[i];
        if (is_vowel(current_char)) {
            // Convert vowels to their positions in the alphabet
            int position = (current_char == 'a' || current_char == 'A') ? 1 :
                           (current_char == 'e' || current_char == 'E') ? 5 :
                           (current_char == 'i' || current_char == 'I') ? 9 :
                           (current_char == 'o' || current_char == 'O') ? 15 : 21;
            output[output_index++] = '0' + position; // Convert int to char
        } else {
            // Replace consonants with random characters
            output[output_index++] = random_consonant();
        }
    }
    output[output_index] = '\0'; // Null-term the output string
}

int main() {
    srand(time(0)); // Seed for random number generation
    char input[100];
    char output[200];

    printf("Welcome to the Alien Language Translator!\n");
    printf("Please enter a word to translate: ");
    
    fgets(input, sizeof(input), stdin);
    
    // Remove newline character from input if present
    input[strcspn(input, "\n")] = 0;

    translate_to_alien(input, output);
    printf("Translated Alien Language: %s\n", output);

    return 0;
}