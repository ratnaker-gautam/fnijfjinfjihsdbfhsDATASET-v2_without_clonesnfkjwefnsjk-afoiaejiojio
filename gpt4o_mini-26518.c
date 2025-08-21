//GPT-4o-mini DATASET v1.0 Category: Cat Language Translator ; Style: surprised
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_INPUT_LENGTH 256
#define MAX_OUTPUT_LENGTH 512

// Function to convert English to Cat Language
void translateToCatLanguage(const char *input, char *output) {
    // Cat language sounds
    char *catSounds[] = { "meow", "purr", "hiss", "meow-meow", "mew" };
    int soundIndex, i, j = 0;

    // Scan through each character in the input
    for (i = 0; input[i] != '\0'; i++) {
        // If character is a vowel, convert to cat sound
        if (strchr("aeiouAEIOU", input[i]) != NULL) {
            soundIndex = rand() % (sizeof(catSounds) / sizeof(catSounds[0]));
            j += sprintf(output + j, "%s ", catSounds[soundIndex]);
        } else {
            // Otherwise, just replicate the character
            output[j++] = input[i];
        }
    }
    output[j] = '\0'; // Null-terminate the output string
}

// Function to greet in Cat Language
void meowGreeting() {
    printf("Welcome to the Cat Language Translator! 😺\n");
    printf("Translate your English into adorable Cat Language!\n");
}

// Main function
int main() {
    char input[MAX_INPUT_LENGTH];
    char output[MAX_OUTPUT_LENGTH];

    // Seed the random number generator
    srand(time(NULL));

    meowGreeting(); // Display greeting

    while (1) {
        printf("\nEnter your text in English (or type 'exit' to quit): ");
        fgets(input, sizeof(input), stdin);
        
        // Remove trailing newline character
        input[strcspn(input, "\n")] = 0;

        // Exit if user types "exit"
        if (strcmp(input, "exit") == 0) {
            printf("Bye! Have a purr-fect day! 🐾\n");
            break;
        }

        // Translate to Cat Language
        translateToCatLanguage(input, output);
        
        // Display the output
        printf("In Cat Language: %s\n", output);
    }

    return 0;
}