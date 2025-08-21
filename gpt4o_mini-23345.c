//GPT-4o-mini DATASET v1.0 Category: Alien Language Translator ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STR_LEN 100
#define MAX_LANGUAGES 5

typedef struct {
    char alienWord[MAX_STR_LEN];
    char englishWord[MAX_STR_LEN];
} Translation;

typedef struct {
    char languageName[MAX_STR_LEN];
    int translationCount;
    Translation translations[MAX_STR_LEN];
} Language;

Language languages[MAX_LANGUAGES];
int languageCount = 0;

void addTranslation(char *langName, char *alien, char *english) {
    for (int i = 0; i < languageCount; i++) {
        if (strcmp(languages[i].languageName, langName) == 0) {
            int idx = languages[i].translationCount++;
            strcpy(languages[i].translations[idx].alienWord, alien);
            strcpy(languages[i].translations[idx].englishWord, english);
            return;
        }
    }

    strcpy(languages[languageCount].languageName, langName);
    int idx = languages[languageCount].translationCount++;
    strcpy(languages[languageCount].translations[idx].alienWord, alien);
    strcpy(languages[languageCount].translations[idx].englishWord, english);
    languageCount++;
}

char* translate(char *text, char *langName) {
    for (int i = 0; i < languageCount; i++) {
        if (strcmp(languages[i].languageName, langName) == 0) {
            for (int j = 0; j < languages[i].translationCount; j++) {
                if (strcmp(languages[i].translations[j].alienWord, text) == 0) {
                    return languages[i].translations[j].englishWord;
                }
            }
        }
    }
    return "Translation not found!";
}

void printTranslations(char *langName) {
    for (int i = 0; i < languageCount; i++) {
        if (strcmp(languages[i].languageName, langName) == 0) {
            printf("Translations for %s:\n", langName);
            for (int j = 0; j < languages[i].translationCount; j++) {
                printf("%s = %s\n", languages[i].translations[j].alienWord, languages[i].translations[j].englishWord);
            }
            return;
        }
    }
    printf("Language %s not found!\n", langName);
}

void initTranslations() {
    addTranslation("Zorgon", "Blip", "Greetings");
    addTranslation("Zorgon", "Bloop", "Farewell");
    addTranslation("Zorgon", "Fleeb", "Friend");
    addTranslation("Zorgon", "Zorp", "Enemy");

    addTranslation("Globnark", "Wizzle", "Hello");
    addTranslation("Globnark", "Fuzzle", "Goodbye");
    addTranslation("Globnark", "Squint", "Yes");
    addTranslation("Globnark", "Mirth", "No");
}

int main() {
    char input[MAX_STR_LEN];
    char lang[MAX_STR_LEN];

    initTranslations();

    printf("Enter the alien language you want to translate from (Zorgon/Globnark): ");
    fgets(lang, MAX_STR_LEN, stdin);
    lang[strcspn(lang, "\n")] = 0; // Remove newline

    printf("Available translations:\n");
    printTranslations(lang);

    printf("\nEnter an alien word to translate: ");
    fgets(input, MAX_STR_LEN, stdin);
    input[strcspn(input, "\n")] = 0; // Remove newline

    char *result = translate(input, lang);
    printf("Translation: %s\n", result);

    return 0;
}