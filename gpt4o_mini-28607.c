//GPT-4o-mini DATASET v1.0 Category: Alien Language Translator ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENGTH 256

// Structure to hold mapping of English to Alien language
typedef struct {
    char english[20];
    char alien[20];
} Translation;

// Function prototypes
void initializeTranslations(Translation *translations, int *count);
void translateToAlien(const Translation *translations, int count, const char *input);
void translateToEnglish(const Translation *translations, int count, const char *input);
void displayMenu();

int main() {
    Translation translations[MAX_LENGTH];
    int count = 0;
    char input[MAX_LENGTH];
    int choice;

    // Initialize the translations
    initializeTranslations(translations, &count);

    while (1) {
        displayMenu();
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar();  // To consume the newline character after entering choice

        switch (choice) {
            case 1:
                printf("Enter the English text to translate to Alien: ");
                fgets(input, MAX_LENGTH, stdin);
                input[strcspn(input, "\n")] = 0; // Remove newline character
                translateToAlien(translations, count, input);
                break;
            case 2:
                printf("Enter the Alien text to translate to English: ");
                fgets(input, MAX_LENGTH, stdin);
                input[strcspn(input, "\n")] = 0; // Remove newline character
                translateToEnglish(translations, count, input);
                break;
            case 3:
                printf("Exiting the program...\n");
                exit(0);
            default:
                printf("Invalid option. Please choose again.\n");
        }
    }

    return 0;
}

// Function to initialize translation mappings
void initializeTranslations(Translation *translations, int *count) {
    // Sample mappings
    strcpy(translations[(*count)++].english, "hello");
    strcpy(translations[*count - 1].alien, "zorp");

    strcpy(translations[(*count)++].english, "world");
    strcpy(translations[*count - 1].alien, "blash");

    strcpy(translations[(*count)++].english, "friend");
    strcpy(translations[*count - 1].alien, "gloop");

    strcpy(translations[(*count)++].english, "computer");
    strcpy(translations[*count - 1].alien, "vortek");

    strcpy(translations[(*count)++].english, "alien");
    strcpy(translations[*count - 1].alien, "skree");

    strcpy(translations[(*count)++].english, "language");
    strcpy(translations[*count - 1].alien, "frrl");

    // Add more mappings if necessary...
}

// Function to translate input string to Alien
void translateToAlien(const Translation *translations, int count, const char *input) {
    char *token = strtok(input, " ");
    printf("Translated to Alien: ");

    while (token != NULL) {
        int found = 0;
        for (int i = 0; i < count; i++) {
            if (strcmp(token, translations[i].english) == 0) {
                printf("%s ", translations[i].alien);
                found = 1;
                break;
            }
        }
        if (!found) {
            printf("%s ", token); // If no translation found, print as is
        }
        token = strtok(NULL, " ");
    }
    printf("\n");
}

// Function to translate input string to English
void translateToEnglish(const Translation *translations, int count, const char *input) {
    char *token = strtok(input, " ");
    printf("Translated to English: ");

    while (token != NULL) {
        int found = 0;
        for (int i = 0; i < count; i++) {
            if (strcmp(token, translations[i].alien) == 0) {
                printf("%s ", translations[i].english);
                found = 1;
                break;
            }
        }
        if (!found) {
            printf("%s ", token); // If no translation found, print as is
        }
        token = strtok(NULL, " ");
    }
    printf("\n");
}

// Function to display the main menu
void displayMenu() {
    printf("\n--- Alien Language Translator ---\n");
    printf("1. Translate English to Alien\n");
    printf("2. Translate Alien to English\n");
    printf("3. Exit\n");
}