//Falcon-180B DATASET v1.0 Category: Cat Language Translator ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000

typedef struct {
    char *english;
    char *cat;
} Word;

int main() {
    FILE *dictFile;
    Word dict[MAX_WORDS];
    int numWords = 0;
    char line[100];
    char *token;

    // Open dictionary file
    dictFile = fopen("dictionary.txt", "r");
    if (dictFile == NULL) {
        printf("Error opening dictionary file.\n");
        return 1;
    }

    // Read words from dictionary file
    while (fgets(line, 100, dictFile)!= NULL) {
        token = strtok(line, " ");
        if (token!= NULL) {
            dict[numWords].english = strdup(token);
            token = strtok(NULL, " ");
            if (token!= NULL) {
                dict[numWords].cat = strdup(token);
                numWords++;
            }
        }
    }
    fclose(dictFile);

    // Translate sentence
    char sentence[1000];
    printf("Enter a sentence to translate: ");
    fgets(sentence, 1000, stdin);

    // Tokenize sentence
    char *sentenceToken = strtok(sentence, " ");
    while (sentenceToken!= NULL) {
        // Look up word in dictionary
        int i;
        for (i = 0; i < numWords; i++) {
            if (strcmp(sentenceToken, dict[i].english) == 0) {
                printf("%s ", dict[i].cat);
                break;
            }
        }
        if (i == numWords) {
            // Word not found in dictionary
            printf("%s ", sentenceToken);
        }
        sentenceToken = strtok(NULL, " ");
    }
    printf("\n");

    return 0;
}