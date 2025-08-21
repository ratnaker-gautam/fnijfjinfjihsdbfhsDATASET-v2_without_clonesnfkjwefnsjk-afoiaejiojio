//Falcon-180B DATASET v1.0 Category: Cat Language Translator ; Style: unmistakable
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
    char line[256];
    int numWords = 0;
    Word words[MAX_WORDS];

    dictFile = fopen("dictionary.txt", "r");
    if (dictFile == NULL) {
        printf("Error opening dictionary file\n");
        exit(1);
    }

    while (fgets(line, 256, dictFile)!= NULL) {
        if (numWords >= MAX_WORDS) {
            printf("Dictionary is too large\n");
            exit(1);
        }
        char *token = strtok(line, " ");
        while (token!= NULL) {
            if (numWords >= MAX_WORDS) {
                printf("Dictionary is too large\n");
                exit(1);
            }
            words[numWords].english = strdup(token);
            words[numWords].cat = NULL;
            numWords++;
            token = strtok(NULL, " ");
        }
    }

    fclose(dictFile);

    printf("Enter a sentence to translate:\n");
    char sentence[256];
    fgets(sentence, 256, stdin);

    char *token = strtok(sentence, " ");
    while (token!= NULL) {
        int i;
        for (i = 0; i < numWords; i++) {
            if (strcmp(token, words[i].english) == 0) {
                printf("%s ", words[i].cat);
                break;
            }
        }
        if (i == numWords) {
            printf("%s ", token);
        }
        token = strtok(NULL, " ");
    }

    printf("\n");

    return 0;
}