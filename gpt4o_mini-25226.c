//GPT-4o-mini DATASET v1.0 Category: Alien Language Translator ; Style: introspective
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_WORD_LENGTH 50
#define MAX_TRANSLATIONS 100

typedef struct {
    char english[MAX_WORD_LENGTH];
    char alien[MAX_WORD_LENGTH];
} Translation;

Translation dictionary[MAX_TRANSLATIONS];
int translation_count = 0;

// Function to add a translation to the dictionary
void add_translation(const char* english, const char* alien) {
    if (translation_count < MAX_TRANSLATIONS) {
        strncpy(dictionary[translation_count].english, english, MAX_WORD_LENGTH);
        strncpy(dictionary[translation_count].alien, alien, MAX_WORD_LENGTH);
        translation_count++;
        printf("Added translation: %s -> %s\n", english, alien);
    } else {
        printf("Dictionary is full! Cannot add more translations.\n");
    }
}

// Function to translate English to Alien Language
void translate_to_alien(const char* input) {
    char* token = strtok((char*)input, " ");
    printf("English to Alien: ");
    
    while (token != NULL) {
        int found = 0;
        for (int i = 0; i < translation_count; i++) {
            if (strcmp(token, dictionary[i].english) == 0) {
                printf("%s ", dictionary[i].alien);
                found = 1;
                break;
            }
        }
        if (!found) {
            printf("%s ", token); // If no translation found, keep the same word
        }
        token = strtok(NULL, " ");
    }
    printf("\n");
}

// Function to translate Alien Language to English
void translate_to_english(const char* input) {
    char* token = strtok((char*)input, " ");
    printf("Alien to English: ");
    
    while (token != NULL) {
        int found = 0;
        for (int i = 0; i < translation_count; i++) {
            if (strcmp(token, dictionary[i].alien) == 0) {
                printf("%s ", dictionary[i].english);
                found = 1;
                break;
            }
        }
        if (!found) {
            printf("%s ", token); // If no translation found, keep the same word
        }
        token = strtok(NULL, " ");
    }
    printf("\n");
}

// Main function with interaction loop
int main() {
    printf("Welcome to the C Alien Language Translator!\n");

    // Add translations to the dictionary
    add_translation("hello", "xylor");
    add_translation("friend", "garnok");
    add_translation("alien", "qwirn");
    add_translation("language", "plaxol");
    add_translation("code", "zortan");

    char input[MAX_WORD_LENGTH * 10];
    int choice;

    do {
        printf("\nChoose an option:\n");
        printf("1. Translate English to Alien Language\n");
        printf("2. Translate Alien Language to English\n");
        printf("3. Add a new translation\n");
        printf("0. Exit\n");
        printf("Your choice: ");
        scanf("%d", &choice);
        getchar(); // To consume the newline character

        switch (choice) {
            case 1:
                printf("Enter English text: ");
                fgets(input, sizeof(input), stdin);
                input[strcspn(input, "\n")] = 0; // Remove newline character
                translate_to_alien(input);
                break;

            case 2:
                printf("Enter Alien text: ");
                fgets(input, sizeof(input), stdin);
                input[strcspn(input, "\n")] = 0; // Remove newline character
                translate_to_english(input);
                break;

            case 3: {
                char english[MAX_WORD_LENGTH], alien[MAX_WORD_LENGTH];
                printf("Enter English word: ");
                fgets(english, sizeof(english), stdin);
                printf("Enter Alien translation: ");
                fgets(alien, sizeof(alien), stdin);
                english[strcspn(english, "\n")] = 0; // Remove newline character
                alien[strcspn(alien, "\n")] = 0; // Remove newline character
                add_translation(english, alien);
                break;
            }

            case 0:
                printf("Exiting the translator. Goodbye!\n");
                break;

            default:
                printf("Invalid choice. Please try again.\n");
                break;
        }

    } while (choice != 0);

    return 0;
}