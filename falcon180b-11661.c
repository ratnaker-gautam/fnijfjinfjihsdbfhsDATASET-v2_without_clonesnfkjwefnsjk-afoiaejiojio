//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    char translation[MAX_WORD_LENGTH];
} WordTranslation;

int main() {
    FILE *dictFile;
    char line[MAX_WORD_LENGTH];
    WordTranslation translations[MAX_WORDS];
    int numTranslations = 0;

    dictFile = fopen("alien_dict.txt", "r");

    if (dictFile == NULL) {
        printf("Error: Could not open dictionary file.\n");
        return 1;
    }

    while (fgets(line, sizeof(line), dictFile)!= NULL) {
        if (numTranslations >= MAX_WORDS) {
            printf("Error: Dictionary file too large.\n");
            fclose(dictFile);
            return 1;
        }

        char *word = strtok(line, " ");
        char *translation = strtok(NULL, " ");

        if (word == NULL || translation == NULL) {
            printf("Error: Invalid dictionary entry.\n");
            fclose(dictFile);
            return 1;
        }

        strcpy(translations[numTranslations].word, word);
        strcpy(translations[numTranslations].translation, translation);

        numTranslations++;
    }

    fclose(dictFile);

    char input[MAX_WORD_LENGTH];
    printf("Enter a sentence to translate:\n");
    fgets(input, sizeof(input), stdin);

    int inputLength = strlen(input);
    char *token = strtok(input, " ");

    while (token!= NULL) {
        int i;
        for (i = 0; i < numTranslations; i++) {
            if (strcmp(token, translations[i].word) == 0) {
                printf("%s ", translations[i].translation);
                break;
            }
        }

        if (i == numTranslations) {
            printf("%s ", token);
        }

        token = strtok(NULL, " ");
    }

    printf("\n");

    return 0;
}