//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORD_LENGTH 255

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int compareWords(const void* a, const void* b) {
    const WordCount* w1 = a;
    const WordCount* w2 = b;
    return strcmp(w1->word, w2->word);
}

void countWords(char* text, WordCount* wordCounts, int numWordCounts) {
    char* word = strtok(text, " \t\n\r\f\v.,;:!?()[]{}<>");
    while (word!= NULL) {
        int i;
        for (i = 0; i < numWordCounts; i++) {
            if (strcmp(wordCounts[i].word, word) == 0) {
                wordCounts[i].count++;
                break;
            }
        }
        if (i == numWordCounts) {
            if (numWordCounts >= MAX_WORD_LENGTH) {
                printf("Error: Maximum number of words reached.\n");
                exit(1);
            }
            strncpy(wordCounts[numWordCounts].word, word, MAX_WORD_LENGTH - 1);
            wordCounts[numWordCounts].word[MAX_WORD_LENGTH - 1] = '\0';
            wordCounts[numWordCounts].count = 1;
            numWordCounts++;
        }
        word = strtok(NULL, " \t\n\r\f\v.,;:!?()[]{}<>");
    }
}

void printWordCounts(WordCount* wordCounts, int numWordCounts) {
    qsort(wordCounts, numWordCounts, sizeof(WordCount), compareWords);
    printf("Word Counts:\n");
    for (int i = 0; i < numWordCounts; i++) {
        printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
    }
}

int main(int argc, char** argv) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }
    FILE* file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error: Could not open file.\n");
        return 1;
    }
    char text[1024];
    WordCount wordCounts[MAX_WORD_LENGTH];
    int numWordCounts = 0;
    while (fgets(text, sizeof(text), file)!= NULL) {
        countWords(text, wordCounts, numWordCounts);
    }
    fclose(file);
    printWordCounts(wordCounts, numWordCounts);
    return 0;
}