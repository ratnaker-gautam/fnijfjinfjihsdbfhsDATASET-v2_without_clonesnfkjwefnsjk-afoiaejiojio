//GPT-4o-mini DATASET v1.0 Category: Cat Language Translator ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define maximum lengths for input and output
#define MAX_LENGTH 1024
#define MAX_WORD_LENGTH 100

// Function to translate English words to Cat Language
char *translateToCat(const char *word) {
    static char catWord[MAX_WORD_LENGTH];
    snprintf(catWord, sizeof(catWord), "%s-meow", word);
    return catWord;
}

// Function to print the translated sentence
void printTranslation(const char *input) {
    char word[MAX_WORD_LENGTH];
    int position = 0, length = strlen(input);

    printf("Cat Language Translation: ");
    for (int i = 0; i <= length; i++) {
        if (input[i] == ' ' || input[i] == '\0') {
            if (position > 0) {
                word[position] = '\0';
                printf("%s ", translateToCat(word));
                position = 0;
            }
        } else {
            if (position < MAX_WORD_LENGTH - 1) {
                word[position++] = input[i];
            }
        }
    }
    printf("\n");
}

// Main function
int main() {
    char input[MAX_LENGTH];

    printf("Welcome to the Cat Language Translator!\n");
    printf("Please enter a sentence in English: ");
    
    // Read input from user
    if (fgets(input, sizeof(input), stdin) != NULL) {
        // Remove the newline character if present
        input[strcspn(input, "\n")] = '\0';
        printTranslation(input);
    } else {
        fprintf(stderr, "Error reading input.\n");
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}