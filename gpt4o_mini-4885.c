//GPT-4o-mini DATASET v1.0 Category: Alien Language Translator ; Style: funny
#include <stdio.h>
#include <string.h>

#define MAX_WORD_LENGTH 100
#define MAX_INPUT_LENGTH 1000

// Alien words are just a little bit... silly!
const char* translateWord(const char* word) {
    // Let's see what we have for our dear Earthlings
    if (strcmp(word, "hello") == 0) return "gloop";
    if (strcmp(word, "friend") == 0) return "blorp";
    if (strcmp(word, "space") == 0) return "zogger";
    if (strcmp(word, "cat") == 0) return "wigglyfluff";
    if (strcmp(word, "dog") == 0) return "snoozle";
    if (strcmp(word, "robot") == 0) return "clankity-clank";
    if (strcmp(word, "love") == 0) return "squishy-boop";
    if (strcmp(word, "food") == 0) return "nom-nom-blorp";
    if (strcmp(word, "human") == 0) return "squiggly-wump";
    // Any other woeful word translates to a delightful 'zibber-zabber'
    return "zibber-zabber"; 
}

void translateToAlienLanguage(const char* input, char* output) {
    char word[MAX_WORD_LENGTH];
    int j = 0; // For output string indexing
    int k = 0; // For word indexing

    // Go through each letter of the input
    for (int i = 0; ; i++) {
        // Check if we hit the end of the string
        if (input[i] == ' ' || input[i] == '\0') {
            word[k] = '\0'; // Null-terminate the current word
            // Translate the found word
            const char* translation = translateWord(word);
            // Add to output with a space
            while (*translation) {
                output[j++] = *translation++;
            }
            output[j++] = ' '; // Space between words
            k = 0; // Reset word index
            if (input[i] == '\0') break; // End loop if we reach the end of input
        } else {
            // Add character to the current word
            word[k++] = input[i];
        }
    }
    output[j] = '\0'; // Null-terminate the output string
}

int main() {
    char input[MAX_INPUT_LENGTH];
    char output[MAX_INPUT_LENGTH]; // To hold the alien language translation
    
    printf("Welcome to the Galactic Language Translator! \n");
    printf("Enter a message in English, and I'll turn it into something alien-tastic!\n");
    printf("Type 'exit' to buzz out!\n");
    
    while (1) {
        printf("Your message: ");
        fgets(input, MAX_INPUT_LENGTH, stdin); // Read user input
        input[strcspn(input, "\n")] = 0; // Remove newline character

        // Check for exit command
        if (strcmp(input, "exit") == 0) {
            printf("Uh-oh! You are leaving the saucer. Bye-bye!\n");
            break;
        }

        // Translate input to alien language
        translateToAlienLanguage(input, output);
        
        // Display the alien translation
        printf("Alien translation: %s\n", output);
    }

    return 0;
}