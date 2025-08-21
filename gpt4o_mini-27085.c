//GPT-4o-mini DATASET v1.0 Category: Cat Language Translator ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_TRANSLATION_LENGTH 500

// A structure to hold the mapping from English to Cat Language
typedef struct {
    char english[MAX_WORD_LENGTH];
    char catLanguage[MAX_WORD_LENGTH];
} Translation;

// Function prototypes
void initializeTranslations(Translation *translations, int *count);
void translateToCatLanguage(const char *input, const Translation *translations, int count);
void toLowercase(char *str);
int isCatWord(const char *word, const Translation *translations, int count);
void printTranslations(const Translation *translations, int count);

int main() {
    Translation translations[MAX_TRANSLATION_LENGTH];
    int translationCount = 0;

    // Initialize the translations
    initializeTranslations(translations, &translationCount);

    char input[MAX_TRANSLATION_LENGTH];
    printf("Welcome to the Cat Language Translator!\n");
    printf("Type a sentence in English, and I will translate it to Cat Language.\n");
    printf("Type 'exit' to quit the translator.\n");

    while (1) {
        printf("\nEnter your sentence: ");
        fgets(input, sizeof(input), stdin);
        input[strcspn(input, "\n")] = 0; // Remove the newline character

        if (strcmp(input, "exit") == 0) {
            printf("Thank you for using the Cat Language Translator. Goodbye!\n");
            break;
        }

        translateToCatLanguage(input, translations, translationCount);
    }

    return 0;
}

void initializeTranslations(Translation *translations, int *count) {
    strcpy(translations[*count].english, "hello");
    strcpy(translations[*count].catLanguage, "meow");
    (*count)++;

    strcpy(translations[*count].english, "friend");
    strcpy(translations[*count].catLanguage, "purr");
    (*count)++;

    strcpy(translations[*count].english, "happy");
    strcpy(translations[*count].catLanguage, "purrrr");
    (*count)++;

    strcpy(translations[*count].english, "food");
    strcpy(translations[*count].catLanguage, "nomnom");
    (*count)++;

    strcpy(translations[*count].english, "love");
    strcpy(translations[*count].catLanguage, "pawsitive");
    (*count)++;

    strcpy(translations[*count].english, "sleep");
    strcpy(translations[*count].catLanguage, "zzzz");
    (*count)++;
}

void translateToCatLanguage(const char *input, const Translation *translations, int count) {
    char *token;
    char tempInput[MAX_TRANSLATION_LENGTH];
    strcpy(tempInput, input);
    
    printf("Cat Translation: ");
    token = strtok(tempInput, " ");

    while (token != NULL) {
        toLowercase(token);
        int found = isCatWord(token, translations, count);
        if (found != -1) {
            printf("%s ", translations[found].catLanguage);
        } else {
            printf("%s ", token); // Output the original word if not found
        }
        token = strtok(NULL, " ");
    }
    printf("\n");
}

void toLowercase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

int isCatWord(const char *word, const Translation *translations, int count) {
    for (int i = 0; i < count; i++) {
        if (strcmp(word, translations[i].english) == 0) {
            return i;
        }
    }
    return -1; // Not found
}

void printTranslations(const Translation *translations, int count) {
    printf("Available Translations:\n");
    for (int i = 0; i < count; i++) {
        printf("'%s' in Cat Language is '%s'\n", translations[i].english, translations[i].catLanguage);
    }
}