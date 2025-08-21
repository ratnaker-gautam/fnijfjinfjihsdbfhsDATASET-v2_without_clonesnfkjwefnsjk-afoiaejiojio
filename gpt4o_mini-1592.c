//GPT-4o-mini DATASET v1.0 Category: Alien Language Translator ; Style: puzzling
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Function to transform a word into alien language
char* alienTransform(const char* word) {
    int len = strlen(word);
    char* alienWord = (char*) malloc((len * 2 + 1) * sizeof(char)); // Allocate enough space

    if (!alienWord) {
        return NULL; // Check for memory allocation failure
    }

    int j = 0;
    for (int i = 0; i < len; i++) {
        alienWord[j++] = word[i]; // Preserve original character
        alienWord[j++] = 'Z'; // Add alien suffix 'Z'
    }
    alienWord[j] = '\0'; // Null-terminate the string
    return alienWord;
}

// Function to read a line of text
void readLine(char* buffer, int size) {
    fgets(buffer, size, stdin);
    buffer[strcspn(buffer, "\n")] = 0; // Remove the trailing newline
}

// Main function
int main() {
    printf("Welcome to the Alien Language Translator!\n");
    printf("Enter a sentence to translate to the alien language:\n");
    
    // Prepare for reading user input
    char input[256];
    readLine(input, sizeof(input));
    
    // Split input into words and translate
    char* word = strtok(input, " ");
    while (word != NULL) {
        char* alienWord = alienTransform(word); // Transform the word
        if (alienWord) {
            printf("%s ", alienWord); // Output the transformed word
            free(alienWord); // Don't forget to free allocated memory
        } else {
            printf("Memory allocation failed. Exiting translator...\n");
            return 1; // Exit if memory allocation fails
        }
        word = strtok(NULL, " "); // Get the next word
    }
    printf("\nTranslation complete. May the alien wisdom guide you!\n");
    return 0;
}