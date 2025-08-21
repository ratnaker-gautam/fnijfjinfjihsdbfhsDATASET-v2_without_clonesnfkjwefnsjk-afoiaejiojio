//MISTRAL-7B DATASET v1.0 Category: Text Summarizer ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define WORD_LENGTH 50

typedef struct {
    char word[WORD_LENGTH];
    int frequency;
} Word;

void toLowerCase(char *str) {
    for (int i = 0; str[i] != '\0'; i++) {
        str[i] = tolower(str[i]);
    }
}

int main() {
    char text[10000];
    int numWords = 0;
    Word words[MAX_WORDS];

    printf("Enter the text: ");
    fgets(text, sizeof(text), stdin);
    toLowerCase(text);
    text[strcspn(text, "\n")] = '\0';

    char wordsArr[100][WORD_LENGTH];
    int wordsCount = 0;
    char *token = strtok(text, " .,\n");

    while (token != NULL) {
        strcpy(wordsArr[wordsCount], token);
        int index = -1;

        for (int i = 0; i < numWords; i++) {
            if (strcmp(words[i].word, token) == 0) {
                index = i;
                break;
            }
        }

        if (index == -1) {
            strcpy(words[numWords].word, token);
            numWords++;
        }

        words[index].frequency++;
        token = strtok(NULL, " .,\n");
        wordsCount++;
    }

    printf("\nText summary:\n");

    for (int i = 0; i < numWords && i < 10; i++) {
        printf("%d. %s - %d\n", i + 1, words[i].word, words[i].frequency);
    }

    return 0;
}