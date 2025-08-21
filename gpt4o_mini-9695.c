//GPT-4o-mini DATASET v1.0 Category: Alien Language Translator ; Style: detailed
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_LENGTH 100
#define DICTIONARY_SIZE 10

// Structure to map English words to alien words
typedef struct {
    char *english;
    char *alien;
} Dictionary;

// Function to transform unrecognized words
char* transformToAlien(char *word) {
    int len = strlen(word);
    // Convert to alien by reversing and adding "Z" at the end
    char *alienWord = (char *)malloc((len + 2) * sizeof(char));
    for (int i = 0; i < len; i++) {
        alienWord[i] = word[len - 1 - i];
    }
    alienWord[len] = 'Z'; // Adding a 'Z' to the end
    alienWord[len + 1] = '\0'; // Null terminator
    return alienWord;
}

// Function to translate English text to alien language
void translateToAlien(char *input, Dictionary dict[], int dictSize) {
    char *token = strtok(input, " ");
    printf("Alien Translation: ");
    
    while (token != NULL) {
        int found = 0;
        for (int i = 0; i < dictSize; i++) {
            if (strcmp(token, dict[i].english) == 0) {
                printf("%s ", dict[i].alien);
                found = 1;
                break;
            }
        }
        
        if (!found) {
            char *alien = transformToAlien(token);
            printf("%s ", alien);
            free(alien); // Release the allocated memory for transformed word
        }
        
        token = strtok(NULL, " ");
    }
    printf("\n");
}

int main() {
    // Initialize dictionary for English to Alien translation
    Dictionary dict[DICTIONARY_SIZE] = {
        {"hello", "gzfun"},
        {"world", "rolf"},
        {"alien", "qaxio"},
        {"language", "darvin"},
        {"program", "nefso"},
        {"earth", "sultra"},
        {"friend", "trovok"},
        {"space", "keldron"},
        {"star", "zennor"},
        {"universe", "glarvix"}
    };
    
    char input[MAX_LENGTH];
    
    printf("Welcome to the Alien Language Translator!\n");
    printf("Enter a sentence to translate (max %d characters):\n", MAX_LENGTH - 1);
    
    // Get user input
    if (fgets(input, MAX_LENGTH, stdin) != NULL) {
        // Remove trailing newline character
        input[strcspn(input, "\n")] = 0;
        
        // Call the translation function
        translateToAlien(input, dict, DICTIONARY_SIZE);
    } else {
        printf("Input error. Please try again.\n");
    }
    
    return 0;
}