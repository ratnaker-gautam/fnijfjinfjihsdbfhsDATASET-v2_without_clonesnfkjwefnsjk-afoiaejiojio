//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 100000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH + 1];
    int frequency;
} WordFrequency;

int compareWords(const void *a, const void *b) {
    WordFrequency *wordA = (WordFrequency *) a;
    WordFrequency *wordB = (WordFrequency *) b;

    return strcmp(wordA->word, wordB->word);
}

int main() {
    FILE *file;
    char line[MAX_WORD_LENGTH + 1];
    char word[MAX_WORD_LENGTH + 1];
    WordFrequency words[MAX_WORDS];
    int numWords = 0;

    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error opening input file.\n");
        exit(1);
    }

    while (fgets(line, MAX_WORD_LENGTH + 1, file)!= NULL) {
        char *token = strtok(line, " \t\r\n\f\v");
        while (token!= NULL) {
            strcpy(word, token);
            if (numWords >= MAX_WORDS) {
                printf("Maximum number of words reached.\n");
                exit(1);
            }
            int i;
            for (i = 0; i < numWords; i++) {
                if (strcmp(words[i].word, word) == 0) {
                    words[i].frequency++;
                    break;
                }
            }
            if (i == numWords) {
                strcpy(words[numWords].word, word);
                words[numWords].frequency = 1;
                numWords++;
            }
            token = strtok(NULL, " \t\r\n\f\v");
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