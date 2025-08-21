//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LEN 50

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} WordCount;

int main() {
    FILE* inputFile = fopen("input.txt", "r");
    if (inputFile == NULL) {
        printf("Error opening input file.\n");
        return 1;
    }

    WordCount words[MAX_WORDS];
    int numWords = 0;

    char line[MAX_WORD_LEN];
    while (fgets(line, MAX_WORD_LEN, inputFile)!= NULL) {
        char* token = strtok(line, " \n\t\r\f\v");
        while (token!= NULL) {
            if (numWords >= MAX_WORDS) {
                printf("Maximum number of words reached.\n");
                break;
            }

            WordCount* wc = &words[numWords];
            strcpy(wc->word, token);
            wc->count = 1;

            numWords++;

            token = strtok(NULL, " \n\t\r\f\v");
        }
    }

    fclose(inputFile);

    printf("Enter an alien word to translate:\n");
    char alienWord[MAX_WORD_LEN];
    fgets(alienWord, MAX_WORD_LEN, stdin);
    alienWord[strcspn(alienWord, "\n")] = '\0';

    int i;
    for (i = 0; i < numWords; i++) {
        if (strcmp(words[i].word, alienWord) == 0) {
            printf("Translation: %s\n", words[i].word);
            return 0;
        }
    }

    printf("No translation found.\n");
    return 1;
}