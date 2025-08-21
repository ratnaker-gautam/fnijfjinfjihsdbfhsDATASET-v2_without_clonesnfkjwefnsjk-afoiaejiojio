//GPT-4o-mini DATASET v1.0 Category: Cat Language Translator ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 100
#define MAX_WORD_LENGTH 20
#define MAX_INPUT_LENGTH 256

// Struct to hold the translation dictionary
typedef struct {
    char english[MAX_WORD_LENGTH];
    char catLanguage[MAX_WORD_LENGTH];
} TranslationPair;

// Function prototypes
void initializeDictionary(TranslationPair dictionary[], int *size);
void translateToCatLanguage(TranslationPair dictionary[], int size);
void translateToEnglish(TranslationPair dictionary[], int size);
void displayMenu();

int main() {
    int choice;
    TranslationPair dictionary[MAX_WORDS];
    int dictionarySize;

    initializeDictionary(dictionary, &dictionarySize);

    do {
        displayMenu();
        printf("Choose an option (1-3): ");
        scanf("%d", &choice);
        getchar(); // Consume newline

        switch (choice) {
            case 1:
                translateToCatLanguage(dictionary, dictionarySize);
                break;
            case 2:
                translateToEnglish(dictionary, dictionarySize);
                break;
            case 3:
                printf("Exiting the translator. Goodbye!\n");
                break;
            default:
                printf("Invalid choice! Please try again.\n");
        }
    } while (choice != 3);

    return 0;
}

void initializeDictionary(TranslationPair dictionary[], int *size) {
    // Sample translations (expandable)
    strcpy(dictionary[0].english, "hello");
    strcpy(dictionary[0].catLanguage, "meow");

    strcpy(dictionary[1].english, "goodbye");
    strcpy(dictionary[1].catLanguage, "purr");

    strcpy(dictionary[2].english, "food");
    strcpy(dictionary[2].catLanguage, "munch");

    strcpy(dictionary[3].english, "friend");
    strcpy(dictionary[3].catLanguage, "paw");

    *size = 4; // Number of entries in the dictionary
}

void translateToCatLanguage(TranslationPair dictionary[], int size) {
    char input[MAX_INPUT_LENGTH];
    char *token;
    int found;

    printf("Enter a sentence in English (max 256 characters): ");
    fgets(input, MAX_INPUT_LENGTH, stdin);
    input[strcspn(input, "\n")] = 0; // Remove newline

    token = strtok(input, " ");
    printf("Translation in Cat Language:\n");

    while (token != NULL) {
        found = 0;

        for (int i = 0; i < size; i++) {
            if (strcmp(token, dictionary[i].english) == 0) {
                printf("%s ", dictionary[i].catLanguage);
                found = 1;
                break;
            }
        }

        if (!found) {
            printf("%s ", token); // Untranslated words stay the same
        }

        token = strtok(NULL, " ");
    }

    printf("\n");
}

void translateToEnglish(TranslationPair dictionary[], int size) {
    char input[MAX_INPUT_LENGTH];
    char *token;
    int found;

    printf("Enter a sentence in Cat Language (max 256 characters): ");
    fgets(input, MAX_INPUT_LENGTH, stdin);
    input[strcspn(input, "\n")] = 0; // Remove newline

    token = strtok(input, " ");
    printf("Translation in English:\n");

    while (token != NULL) {
        found = 0;

        for (int i = 0; i < size; i++) {
            if (strcmp(token, dictionary[i].catLanguage) == 0) {
                printf("%s ", dictionary[i].english);
                found = 1;
                break;
            }
        }

        if (!found) {
            printf("%s ", token); // Untranslated words stay the same
        }

        token = strtok(NULL, " ");
    }

    printf("\n");
}

void displayMenu() {
    printf("\n=== Cat Language Translator ===\n");
    printf("1. Translate English to Cat Language\n");
    printf("2. Translate Cat Language to English\n");
    printf("3. Exit\n");
}