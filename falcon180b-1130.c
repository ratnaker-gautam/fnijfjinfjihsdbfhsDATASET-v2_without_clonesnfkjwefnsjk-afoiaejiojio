//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_WORD_COUNT 100000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFrequency;

int compareWords(const void *a, const void *b) {
    WordFrequency *wordA = (WordFrequency *)a;
    WordFrequency *wordB = (WordFrequency *)b;

    return strcmp(wordA->word, wordB->word);
}

int main() {
    FILE *file;
    char line[1024];
    char word[MAX_WORD_LENGTH];
    WordFrequency *wordFrequencies = NULL;
    int numWords = 0;
    int i;

    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error opening input file.\n");
        return 1;
    }

    while (fgets(line, sizeof(line), file)!= NULL) {
        char *token = strtok(line, ",.?!;:\"'");
        while (token!= NULL) {
            strcpy(word, token);
            for (i = 0; i < strlen(word); i++) {
                word[i] = tolower(word[i]);
            }
            WordFrequency *frequency = (WordFrequency *)bsearch(&word, wordFrequencies, numWords, sizeof(WordFrequency), compareWords);
            if (frequency == NULL) {
                if (numWords >= MAX_WORD_COUNT) {
                    printf("Error: Maximum number of words reached.\n");
                    return 1;
                }
                frequency = (WordFrequency *)malloc(sizeof(WordFrequency));
                strcpy(frequency->word, word);
                frequency->count = 1;
                wordFrequencies = (WordFrequency *)realloc(wordFrequencies, sizeof(WordFrequency) * (numWords + 1));
                wordFrequencies[numWords] = *frequency;
                numWords++;
            } else {
                frequency->count++;
            }
            token = strtok(NULL, ",.?!;:\"'");
        }
    }

    fclose(file);

    qsort(wordFrequencies, numWords, sizeof(WordFrequency), compareWords);

    for (i = 0; i < numWords; i++) {
        printf("%s: %d\n", wordFrequencies[i].word, wordFrequencies[i].count);
    }

    free(wordFrequencies);

    return 0;
}