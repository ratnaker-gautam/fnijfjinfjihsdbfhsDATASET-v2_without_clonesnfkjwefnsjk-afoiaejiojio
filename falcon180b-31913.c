//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    char translation[MAX_WORD_LENGTH];
} WordTranslation;

int main() {
    char input[MAX_WORD_LENGTH];
    char output[MAX_WORD_LENGTH];
    int numWords = 0;
    WordTranslation translations[MAX_WORDS];

    // Load translations from file
    FILE *file = fopen("translations.txt", "r");
    if (file == NULL) {
        printf("Error loading translations\n");
        return 1;
    }

    char line[MAX_WORD_LENGTH];
    while (fgets(line, MAX_WORD_LENGTH, file)!= NULL) {
        char *word = strtok(line, " ");
        char *translation = strtok(NULL, " ");

        if (word == NULL || translation == NULL) {
            continue;
        }

        strcpy(translations[numWords].word, word);
        strcpy(translations[numWords].translation, translation);
        numWords++;
    }

    fclose(file);

    // Main loop
    while (1) {
        printf("Enter a word to translate: ");
        fgets(input, MAX_WORD_LENGTH, stdin);
        input[strcspn(input, "\n")] = '\0';

        if (strcmp(input, "quit") == 0) {
            break;
        }

        int i;
        for (i = 0; i < numWords; i++) {
            if (strcmp(input, translations[i].word) == 0) {
                strcpy(output, translations[i].translation);
                printf("Translation: %s\n", output);
                break;
            }
        }

        if (i == numWords) {
            printf("Unknown word\n");
        }
    }

    return 0;
}