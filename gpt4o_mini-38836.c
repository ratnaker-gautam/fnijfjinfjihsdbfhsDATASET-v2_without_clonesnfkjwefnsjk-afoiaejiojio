//GPT-4o-mini DATASET v1.0 Category: Alien Language Translator ; Style: lively
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT_LENGTH 256

// Function to convert to Alien language
void translateToAlien(char *input, char *output) {
    char *alienVowels = "aeiou";
    char *alienSounds[] = {"@l", "3l", "!0", "*u", "#i"}; // Alien representations
    char consonants[][2] = {
        {'b', '9'}, {'c', 'k'}, {'d', '7'}, {'f', 'p'}, {'g', 'q'}, 
        {'h', 'y'}, {'j', 'x'}, {'k', 'm'}, {'l', 'z'}, {'n', 'v'}, 
        {'p', 't'}, {'r', 'w'}, {'s', 's'}, {'t', 'g'}, {'v', 'c'},
        {'w', 'd'}, {'x', 'h'}, {'y', 'j'}, {'z', 'r'}
    };

    int inputLength = strlen(input);
    output[0] = '\0'; // Reset output string

    // Translate each character
    for (int i = 0; i < inputLength; i++) {
        char ch = tolower(input[i]);
        
        if (strchr(alienVowels, ch)) {
            // Convert vowels using the defined alien sounds
            int index = strchr(alienVowels, ch) - alienVowels;
            strcat(output, alienSounds[index]); // Append the alien sound
        } else if (isalpha(ch)) {
            // Convert consonants
            int found = 0;
            for (int j = 0; j < sizeof(consonants) / sizeof(consonants[0]); j++) {
                if (consonants[j][0] == ch) {
                    char alienChar[2] = {consonants[j][1], '\0'};
                    strcat(output, alienChar); // Append the alien character
                    found = 1;
                    break;
                }
            }
            // If character is not a defined consonant, just append it
            if (!found) {
                strncat(output, &ch, 1);
            }
        } else {
            // Non-alphabetic characters remain unchanged
            strncat(output, &ch, 1);
        }
    }
}

int main() {
    char input[MAX_INPUT_LENGTH];
    char output[MAX_INPUT_LENGTH * 2]; // Output could be significantly longer

    printf("Welcome to the Alien Language Translator!\n");
    printf("Please enter a phrase in English (type 'exit' to quit):\n");

    while (1) {
        printf(">> ");
        fgets(input, sizeof(input), stdin);

        // Remove newline character if present
        input[strcspn(input, "\n")] = 0;

        // Check for 'exit' command
        if (strcmp(input, "exit") == 0) {
            printf("Goodbye, Earthling!\n");
            break;
        }

        // Perform translation
        translateToAlien(input, output);
        printf("Alien translation: %s\n\n", output);
    }

    return 0;
}