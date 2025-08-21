//GPT-4o-mini DATASET v1.0 Category: Alien Language Translator ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORD_LEN 100
#define DICTIONARY_SIZE 20

// Structure to hold English-Alien word mappings
typedef struct {
    char english[MAX_WORD_LEN];
    char alien[MAX_WORD_LEN];
} WordMapping;

// Function prototypes
void initializeDictionary(WordMapping *dictionary);
void translateWord(const WordMapping *dictionary, const char *word);
void displayDictionary(const WordMapping *dictionary);

int main() {
    WordMapping dictionary[DICTIONARY_SIZE];
    int choice;
    char input[MAX_WORD_LEN];

    // Initialize the dictionary with English-Alien word pairs
    initializeDictionary(dictionary);

    printf("Welcome to the Alien Language Translator!\n");
    printf("==========================================\n");

    do {
        printf("\nMenu:\n");
        printf("1. Translate a word\n");
        printf("2. Display the Dictionary\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar(); // Clear the newline character from the input buffer

        switch (choice) {
            case 1:
                printf("Enter a word in English to translate: ");
                fgets(input, sizeof(input), stdin);
                // Remove the newline character
                input[strcspn(input, "\n")] = 0;
                translateWord(dictionary, input);
                break;
            case 2:
                displayDictionary(dictionary);
                break;
            case 3:
                printf("Thank you for using the translator! Goodbye!\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 3);

    return 0;
}

// Initialize the dictionary with some sample word pairs
void initializeDictionary(WordMapping *dictionary) {
    strcpy(dictionary[0].english, "hello");
    strcpy(dictionary[0].alien, "Zylar");
    strcpy(dictionary[1].english, "goodbye");
    strcpy(dictionary[1].alien, "Kreev");
    strcpy(dictionary[2].english, "friend");
    strcpy(dictionary[2].alien, "Throgg");
    strcpy(dictionary[3].english, "enemy");
    strcpy(dictionary[3].alien, "Zentok");
    strcpy(dictionary[4].english, "water");
    strcpy(dictionary[4].alien, "Zhark");
    strcpy(dictionary[5].english, "fire");
    strcpy(dictionary[5].alien, "Gvuln");
    strcpy(dictionary[6].english, "earth");
    strcpy(dictionary[6].alien, "Klyb");
    strcpy(dictionary[7].english, "sky");
    strcpy(dictionary[7].alien, "Wrax");
    strcpy(dictionary[8].english, "star");
    strcpy(dictionary[8].alien, "Lunok");
    strcpy(dictionary[9].english, "moon");
    strcpy(dictionary[9].alien, "Valun");
    strcpy(dictionary[10].english, "peace");
    strcpy(dictionary[10].alien, "Trilok");
    // More sample words could be added here...
}

// Function to translate a given word into alien language
void translateWord(const WordMapping *dictionary, const char *word) {
    int found = 0;
    for (int i = 0; i < DICTIONARY_SIZE; i++) {
        if (strcasecmp(dictionary[i].english, word) == 0) {
            printf("The alien translation for '%s' is '%s'.\n", word, dictionary[i].alien);
            found = 1;
            break;
        }
    }
    if (!found) {
        printf("Translation not found for the word '%s'.\n", word);
    }
}

// Function to display all English-Alien word pairs in the dictionary
void displayDictionary(const WordMapping *dictionary) {
    printf("English - Alien Dictionary:\n");
    printf("===========================\n");
    for (int i = 0; i < DICTIONARY_SIZE; i++) {
        if (strlen(dictionary[i].english) > 0) {
            printf("%s - %s\n", dictionary[i].english, dictionary[i].alien);
        }
    }
}