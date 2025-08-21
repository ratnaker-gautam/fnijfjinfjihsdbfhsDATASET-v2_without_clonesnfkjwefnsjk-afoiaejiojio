//GPT-4o-mini DATASET v1.0 Category: Alien Language Translator ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LEN 100
#define DICT_SIZE 10

// Structure to hold translations
typedef struct {
    char english[MAX_LEN];
    char alien[MAX_LEN];
} Translation;

// Function prototypes
void initializeDictionary(Translation dictionary[]);
void translateToAlien(char *input, Translation dictionary[]);
void translateToEnglish(char *input, Translation dictionary[]);

int main() {
    char input[MAX_LEN];
    Translation dictionary[DICT_SIZE];

    // Initialize the translation dictionary
    initializeDictionary(dictionary);

    printf("Welcome to the C Alien Language Translator!\n");
    printf("Enter 'exit' to quit the program.\n");

    while (1) {
        printf("\nEnter a sentence in English (or 'aalien' to translate back to English): ");
        fgets(input, MAX_LEN, stdin);
        input[strcspn(input, "\n")] = 0;  // Remove the trailing newline character

        // Check for exit condition
        if (strcmp(input, "exit") == 0) {
            printf("Thanks for using the translator! Goodbye!\n");
            break;
        } else if (strcmp(input, "aalien") == 0) {
            // Translation back to English
            char alienInput[MAX_LEN];
            printf("Enter the Alien sentence: ");
            fgets(alienInput, MAX_LEN, stdin);
            alienInput[strcspn(alienInput, "\n")] = 0;  // Remove the trailing newline character
            translateToEnglish(alienInput, dictionary);
        } else {
            // Translate to Alien language
            translateToAlien(input, dictionary);
        }
    }
    return 0;
}

// Function to initialize the translation dictionary
void initializeDictionary(Translation dictionary[]) {
    // Example translations (You can add more)
    strcpy(dictionary[0].english, "hello");
    strcpy(dictionary[0].alien, "holla");

    strcpy(dictionary[1].english, "world");
    strcpy(dictionary[1].alien, "xenon");

    strcpy(dictionary[2].english, "friend");
    strcpy(dictionary[2].alien, "glorf");

    strcpy(dictionary[3].english, "cat");
    strcpy(dictionary[3].alien, "nya");

    strcpy(dictionary[4].english, "dog");
    strcpy(dictionary[4].alien, "woof");

    strcpy(dictionary[5].english, "food");
    strcpy(dictionary[5].alien, "grub");

    strcpy(dictionary[6].english, "love");
    strcpy(dictionary[6].alien, "zork");

    strcpy(dictionary[7].english, "light");
    strcpy(dictionary[7].alien, "blip");

    strcpy(dictionary[8].english, "dark");
    strcpy(dictionary[8].alien, "shad");

    strcpy(dictionary[9].english, "peace");
    strcpy(dictionary[9].alien, "klarn");
}

// Function to translate English to Alien language
void translateToAlien(char *input, Translation dictionary[]) {
    char *token = strtok(input, " ");
    printf("In Alien: ");
    
    while (token != NULL) {
        int found = 0;
        for (int i = 0; i < DICT_SIZE; i++) {
            if (strcmp(token, dictionary[i].english) == 0) {
                printf("%s ", dictionary[i].alien);
                found = 1;
                break;
            }
        }
        if (!found) {
            printf("%s ", token); // Keep the original word if not found
        }
        token = strtok(NULL, " ");
    }
    printf("\n");
}

// Function to translate Alien language back to English
void translateToEnglish(char *input, Translation dictionary[]) {
    char *token = strtok(input, " ");
    printf("In English: ");
    
    while (token != NULL) {
        int found = 0;
        for (int i = 0; i < DICT_SIZE; i++) {
            if (strcmp(token, dictionary[i].alien) == 0) {
                printf("%s ", dictionary[i].english);
                found = 1;
                break;
            }
        }
        if (!found) {
            printf("%s ", token); // Keep the original word if not found
        }
        token = strtok(NULL, " ");
    }
    printf("\n");
}