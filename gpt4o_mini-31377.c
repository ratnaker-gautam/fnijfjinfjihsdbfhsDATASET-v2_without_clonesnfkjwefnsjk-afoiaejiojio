//GPT-4o-mini DATASET v1.0 Category: Cat Language Translator ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORD_LENGTH 50
#define MAX_TRANSLATIONS 100

// Structure to hold translations
typedef struct {
    char english[MAX_WORD_LENGTH];
    char catLanguage[MAX_WORD_LENGTH];
} Translation;

// Function prototypes
void loadTranslations(Translation translations[], int *count);
void translateWord(const Translation translations[], int count, const char *word);
void displayTranslations(const Translation translations[], int count);
void addTranslation(Translation translations[], int *count);
void saveTranslations(const Translation translations[], int count);
void menu();

// Main function
int main() {
    menu();
    return 0;
}

// Menu display
void menu() {
    Translation translations[MAX_TRANSLATIONS];
    int count = 0;
    loadTranslations(translations, &count);

    int choice;
    do {
        printf("\n--- C Cat Language Translator ---\n");
        printf("1. Translate a word\n");
        printf("2. Add a new translation\n");
        printf("3. View all translations\n");
        printf("4. Save translations\n");
        printf("5. Exit\n");
        printf("Select an option: ");
        scanf("%d", &choice);
        getchar(); // to consume newline character

        switch(choice) {
            case 1: {
                char word[MAX_WORD_LENGTH];
                printf("Enter a word to translate: ");
                fgets(word, MAX_WORD_LENGTH, stdin);
                word[strcspn(word, "\n")] = 0; // Remove trailing newline
                translateWord(translations, count, word);
                break;
            }
            case 2:
                addTranslation(translations, &count);
                break;
            case 3:
                displayTranslations(translations, count);
                break;
            case 4:
                saveTranslations(translations, count);
                break;
            case 5:
                printf("Exiting program.\n");
                break;
            default:
                printf("Invalid option, please try again.\n");
                break;
        }
    } while(choice != 5);
}

// Load translations from a file
void loadTranslations(Translation translations[], int *count) {
    FILE *file = fopen("translations.txt", "r");
    if (!file) {
        printf("Translation file not found. Starting with an empty list.\n");
        *count = 0;
        return;
    }

    while (fscanf(file, "%49s %49s", translations[*count].english, translations[*count].catLanguage) == 2) {
        (*count)++;
        if (*count >= MAX_TRANSLATIONS) {
            break;
        }
    }

    fclose(file);
    printf("%d translations loaded.\n", *count);
}

// Perform translation
void translateWord(const Translation translations[], int count, const char *word) {
    for (int i = 0; i < count; i++) {
        if (strcmp(translations[i].english, word) == 0) {
            printf("The word '%s' in Cat Language is: '%s'\n", word, translations[i].catLanguage);
            return;
        }
    }
    printf("Translation not found for the word: '%s'\n", word);
}

// Display all translations
void displayTranslations(const Translation translations[], int count) {
    printf("\n--- All Translations ---\n");
    for (int i = 0; i < count; i++) {
        printf("%s -> %s\n", translations[i].english, translations[i].catLanguage);
    }
}

// Add a new translation
void addTranslation(Translation translations[], int *count) {
    if (*count >= MAX_TRANSLATIONS) {
        printf("Translation list is full. Cannot add more translations.\n");
        return;
    }

    printf("Enter the English word: ");
    fgets(translations[*count].english, MAX_WORD_LENGTH, stdin);
    translations[*count].english[strcspn(translations[*count].english, "\n")] = 0; // Remove trailing newline

    printf("Enter the Cat Language equivalent: ");
    fgets(translations[*count].catLanguage, MAX_WORD_LENGTH, stdin);
    translations[*count].catLanguage[strcspn(translations[*count].catLanguage, "\n")] = 0; // Remove trailing newline

    (*count)++;
    printf("Translation added successfully.\n");
}

// Save translations to a file
void saveTranslations(const Translation translations[], int count) {
    FILE *file = fopen("translations.txt", "w");
    if (!file) {
        printf("Error opening file for saving.\n");
        return;
    }

    for (int i = 0; i < count; i++) {
        fprintf(file, "%s %s\n", translations[i].english, translations[i].catLanguage);
    }

    fclose(file);
    printf("Translations saved successfully.\n");
}