//GEMINI-pro DATASET v1.0 Category: Recursive ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>

// A custom function to generate a random number between two values (inclusive)
int rand_between(int min, int max) {
    return rand() % (max - min + 1) + min;
}

// A custom function to generate a random character from a given string
char rand_char(const char *str) {
    int index = rand_between(0, strlen(str) - 1);
    return str[index];
}

// A custom function to check if a given character is a vowel
int is_vowel(char c) {
    return c == 'a' || c == 'e' || c == 'i' || c == 'o' || c == 'u' ||
           c == 'A' || c == 'E' || c == 'I' || c == 'O' || c == 'U';
}

// The main function
int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Generate a random sentence of a given length
    int sentence_length = rand_between(5, 20);
    char sentence[sentence_length + 1];  // +1 for the null-terminator

    // Generate the first character of the sentence
    sentence[0] = rand_char("ABCDEFGHIJKLMNOPQRSTUVWXYZ");

    // Generate the rest of the sentence
    for (int i = 1; i < sentence_length; i++) {
        // Generate a random character
        char c = rand_char("abcdefghijklmnopqrstuvwxyz");

        // If the previous character was a vowel, make this character a consonant
        if (is_vowel(sentence[i - 1])) {
            while (is_vowel(c)) {
                c = rand_char("abcdefghijklmnopqrstuvwxyz");
            }
        }

        // Add the character to the sentence
        sentence[i] = c;
    }

    // Add a period to the end of the sentence
    sentence[sentence_length] = '.';

    // Print the sentence
    printf("Generated sentence: %s\n", sentence);

    return 0;
}