//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} WordFrequency;

int compareWords(const void* a, const void* b) {
    const WordFrequency* wordA = (const WordFrequency*)a;
    const WordFrequency* wordB = (const WordFrequency*)b;
    return strcmp(wordA->word, wordB->word);
}

void printWordFrequency(WordFrequency* wordFrequency) {
    printf("%-20s %10d\n", "Word", "Frequency");
    printf("----------------------------------------\n");
    for (int i = 0; i < MAX_WORDS; i++) {
        if (wordFrequency[i].frequency > 0) {
            printf("%-20s %10d\n", wordFrequency[i].word, wordFrequency[i].frequency);
        }
    }
}

int main() {
    FILE* file;
    char line[MAX_WORD_LENGTH];
    char* word;
    WordFrequency wordFrequency[MAX_WORDS];

    memset(wordFrequency, 0, sizeof(wordFrequency));

    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error opening input file.\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), file)!= NULL) {
        word = strtok(line, " ");
        while (word!= NULL) {
            if (strlen(word) > 0) {
                int found = 0;
                for (int i = 0; i < MAX_WORDS; i++) {
                    if (strcmp(wordFrequency[i].word, word) == 0) {
                        wordFrequency[i].frequency++;
                        found = 1;
                        break;
                    }
                }
                if (!found) {
                    strcpy(wordFrequency[wordFrequency[0].frequency].word, word);
                    wordFrequency[wordFrequency[0].frequency].frequency = 1;
                    wordFrequency[0].frequency++;
                }
            }
            word = strtok(NULL, " ");
        }
    }

    fclose(file);

    qsort(wordFrequency, MAX_WORDS, sizeof(WordFrequency), compareWords);

    printWordFrequency(wordFrequency);

    return 0;
}