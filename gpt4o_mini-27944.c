//GPT-4o-mini DATASET v1.0 Category: Cat Language Translator ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 256
#define MAX_TRANSLATIONS 50

typedef struct {
    char english[MAX_LINE_LENGTH];
    char catLang[MAX_LINE_LENGTH];
} Translation;

Translation translations[MAX_TRANSLATIONS];
int translationCount = 0;

void loadTranslations(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        fprintf(stderr, "Could not open translation file: %s\n", filename);
        exit(EXIT_FAILURE);
    }

    while (fgets(translations[translationCount].english, MAX_LINE_LENGTH, file) != NULL) {
        // Remove newline character
        translations[translationCount].english[strcspn(translations[translationCount].english, "\n")] = 0;

        if (fgets(translations[translationCount].catLang, MAX_LINE_LENGTH, file) != NULL) {
            translations[translationCount].catLang[strcspn(translations[translationCount].catLang, "\n")] = 0;
            translationCount++;
        }
    }

    fclose(file);
}

const char* translate(const char *sentence) {
    static char translated[MAX_LINE_LENGTH] = "";
    strcpy(translated, sentence);

    for (int i = 0; i < translationCount; i++) {
        char *pos = strstr(translated, translations[i].english);
        if (pos != NULL) {
            // Replace with cat language
            char temp[MAX_LINE_LENGTH];
            strncpy(temp, translated, pos - translated);
            temp[pos - translated] = '\0';
            strcat(temp, translations[i].catLang);
            strcat(temp, pos + strlen(translations[i].english));
            strcpy(translated, temp);
            i = -1; // Start over to catch multiple replacements
        }
    }

    return translated;
}

void displayMenu() {
    printf("Welcome to the Cat Language Translator!\n");
    printf("Please enter a sentence in English:\n");
    printf("(Type 'exit' to quit)\n");
}

int main() {
    loadTranslations("translations.txt");

    char input[MAX_LINE_LENGTH];
    displayMenu();

    while (1) {
        printf("> ");
        fgets(input, MAX_LINE_LENGTH, stdin);
        input[strcspn(input, "\n")] = 0; // Remove newline character

        if (strcmp(input, "exit") == 0) {
            break;
        }

        const char *translated = translate(input);
        printf("Cat Language: %s\n", translated);
    }

    printf("Thank you for using the Cat Language Translator!\n");
    return 0;
}