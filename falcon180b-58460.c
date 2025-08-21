//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} WordFrequency;

void readWordsFromFile(FILE *file, WordFrequency *wordFrequencies) {
    char word[MAX_WORD_LENGTH];
    while (fscanf(file, "%s", word)!= EOF) {
        int i;
        for (i = 0; i < MAX_WORDS; i++) {
            if (strcmp(wordFrequencies[i].word, word) == 0) {
                wordFrequencies[i].frequency++;
                break;
            }
        }
        if (i == MAX_WORDS) {
            printf("Error: Maximum number of words exceeded.\n");
            exit(1);
        }
    }
}

void sortWordsByFrequency(WordFrequency *wordFrequencies) {
    int i, j;
    for (i = 0; i < MAX_WORDS - 1; i++) {
        for (j = i + 1; j < MAX_WORDS; j++) {
            if (wordFrequencies[i].frequency < wordFrequencies[j].frequency) {
                WordFrequency temp = wordFrequencies[i];
                wordFrequencies[i] = wordFrequencies[j];
                wordFrequencies[j] = temp;
            }
        }
    }
}

void printTopWords(WordFrequency *wordFrequencies, int numWords) {
    printf("Top %d most frequent words:\n", numWords);
    int i;
    for (i = 0; i < numWords && i < MAX_WORDS; i++) {
        printf("%s: %d\n", wordFrequencies[i].word, wordFrequencies[i].frequency);
    }
}

int main(int argc, char *argv[]) {
    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error: Could not open file.\n");
        return 1;
    }

    WordFrequency wordFrequencies[MAX_WORDS];
    memset(wordFrequencies, 0, sizeof(wordFrequencies));

    readWordsFromFile(file, wordFrequencies);
    fclose(file);

    sortWordsByFrequency(wordFrequencies);
    printTopWords(wordFrequencies, 10);

    return 0;
}