//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORD_LENGTH 100

typedef struct {
    char *word;
    int count;
} WordCount;

void readFile(FILE *file, char *text) {
    int c;
    while ((c = fgetc(file))!= EOF) {
        if (isalpha(c)) {
            strncat(text, &c, 1);
        }
    }
}

int isWord(char *text) {
    int i = 0;
    while (i < strlen(text) && isalnum(text[i])) {
        i++;
    }
    return i > 0;
}

void countWords(char *text, WordCount *wordCounts, int numWords) {
    char *word = strtok(text, " ");
    while (word!= NULL && numWords > 0) {
        if (isWord(word)) {
            WordCount *wc = NULL;
            for (int i = 0; i < numWords; i++) {
                if (strcmp(wordCounts[i].word, word) == 0) {
                    wc = &wordCounts[i];
                    break;
                }
            }
            if (wc == NULL) {
                wc = &wordCounts[numWords];
                strcpy(wc->word, word);
                numWords++;
            }
            wc->count++;
        }
        word = strtok(NULL, " ");
    }
}

void printWordCounts(WordCount *wordCounts, int numWords) {
    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file %s\n", argv[1]);
        exit(1);
    }

    char text[MAX_WORD_LENGTH];
    readFile(file, text);
    fclose(file);

    int numWords = 0;
    WordCount wordCounts[MAX_WORD_LENGTH];

    countWords(text, wordCounts, numWords);

    printWordCounts(wordCounts, numWords);

    return 0;
}