//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 100
#define MAX_WORD_LEN 20

typedef struct {
    char word[MAX_WORD_LEN];
    char translation[MAX_WORD_LEN];
} WordPair;

int main() {
    char input[MAX_WORD_LEN];
    char word[MAX_WORD_LEN];
    char translation[MAX_WORD_LEN];
    int numWords = 0;
    WordPair wordPairs[MAX_WORDS];

    printf("Welcome to the Alien Language Translator!\n\n");
    printf("Please enter words to translate (type 'quit' when done):\n");

    while (1) {
        printf("> ");
        fgets(input, MAX_WORD_LEN, stdin);
        if (strcmp(input, "quit") == 0) {
            break;
        }
        if (numWords >= MAX_WORDS) {
            printf("Maximum number of words reached!\n");
            continue;
        }
        strcpy(word, input);
        printf("Translation for '%s':\n", word);

        while (1) {
            printf("Enter translation for '%s':\n", word);
            fgets(translation, MAX_WORD_LEN, stdin);
            if (strcmp(translation, "quit") == 0) {
                break;
            }
            if (strcmp(translation, "") == 0) {
                printf("Translation cannot be empty!\n");
                continue;
            }
            strcpy(wordPairs[numWords].word, word);
            strcpy(wordPairs[numWords].translation, translation);
            numWords++;
            break;
        }
    }

    printf("\nTranslations:\n");
    for (int i = 0; i < numWords; i++) {
        printf("'%s' -> '%s'\n", wordPairs[i].word, wordPairs[i].translation);
    }

    return 0;
}