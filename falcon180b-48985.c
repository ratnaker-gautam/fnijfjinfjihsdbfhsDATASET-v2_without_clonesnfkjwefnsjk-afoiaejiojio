//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} WordFrequency;

int compareWords(const void *a, const void *b) {
    return strcmp(((const WordFrequency*)a)->word, ((const WordFrequency*)b)->word);
}

int main(int argc, char *argv[]) {
    FILE *file;
    char line[100];
    char word[50];
    WordFrequency words[MAX_WORDS];
    int numWords = 0;

    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    while (fgets(line, 100, file)!= NULL) {
        int i = 0;
        while (line[i]!= '\0') {
            if (isalpha(line[i])) {
                word[i] = tolower(line[i]);
                i++;
            } else {
                word[i] = '\0';
                break;
            }
        }
        word[i] = '\0';

        int found = 0;
        for (int j = 0; j < numWords; j++) {
            if (strcmp(words[j].word, word) == 0) {
                words[j].frequency++;
                found = 1;
                break;
            }
        }

        if (!found) {
            if (numWords >= MAX_WORDS) {
                printf("Maximum number of words reached.\n");
                break;
            }
            strcpy(words[numWords].word, word);
            words[numWords].frequency = 1;
            numWords++;
        }
    }

    fclose(file);

    qsort(words, numWords, sizeof(WordFrequency), compareWords);

    printf("Word\tFrequency\n");

    for (int i = 0; i < numWords; i++) {
        printf("%s\t%d\n", words[i].word, words[i].frequency);
    }

    return 0;
}