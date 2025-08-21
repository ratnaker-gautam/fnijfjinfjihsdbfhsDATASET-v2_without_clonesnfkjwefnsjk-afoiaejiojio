//GPT-4o-mini DATASET v1.0 Category: Cat Language Translator ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define CAT_LANGUAGE_MAX 100
#define MAX_WORD_LENGTH 20

typedef struct {
    char catSound[MAX_WORD_LENGTH];
    char englishTranslation[MAX_WORD_LENGTH];
    int frequency;
} CatLanguage;

void initializeCatLanguage(CatLanguage *catLang) {
    strcpy(catLang[0].catSound, "meow");
    strcpy(catLang[0].englishTranslation, "hello");
    catLang[0].frequency = 0;

    strcpy(catLang[1].catSound, "purr");
    strcpy(catLang[1].englishTranslation, "content");
    catLang[1].frequency = 0;

    strcpy(catLang[2].catSound, "hiss");
    strcpy(catLang[2].englishTranslation, "warning");
    catLang[2].frequency = 0;

    strcpy(catLang[3].catSound, "scratch");
    strcpy(catLang[3].englishTranslation, "playtime");
    catLang[3].frequency = 0;

    strcpy(catLang[4].catSound, "yowl");
    strcpy(catLang[4].englishTranslation, "attention");
    catLang[4].frequency = 0;
}

int findTranslation(CatLanguage *catLang, const char *sound) {
    for (int i = 0; i < 5; i++) {
        if (strcmp(catLang[i].catSound, sound) == 0) {
            return i;
        }
    }
    return -1;
}

void displayStatistics(CatLanguage *catLang) {
    printf("\nCat Language Statistics:\n");
    printf("===================================================\n");
    printf("Cat Sound\tTranslation\tFrequency\n");
    printf("---------------------------------------------------\n");
    for (int i = 0; i < 5; i++) {
        printf("%-10s\t%-10s\t%d\n", catLang[i].catSound, catLang[i].englishTranslation, catLang[i].frequency);
    }
    printf("===================================================\n");
}

int main() {
    CatLanguage catLang[CAT_LANGUAGE_MAX];
    initializeCatLanguage(catLang);
    
    char input[MAX_WORD_LENGTH];
    char continueTranslation[3];

    do {
        printf("Translate Cat Language to English! (type a cat sound or 'exit' to quit): ");
        scanf("%s", input);

        if (strcmp(input, "exit") == 0) {
            break;
        }

        int index = findTranslation(catLang, input);
        if (index != -1) {
            printf("The translation for '%s' is: '%s'\n", catLang[index].catSound, catLang[index].englishTranslation);
            catLang[index].frequency++;
        } else {
            printf("Sorry, I don't know that sound!\n");
        }
        
        displayStatistics(catLang);

        printf("Do you want to translate another sound? (yes/no): ");
        scanf("%s", continueTranslation);

    } while (strcmp(continueTranslation, "yes") == 0);

    printf("Thanks for using the Cat Language Translator!\n");
    return 0;
}