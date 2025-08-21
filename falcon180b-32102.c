//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORD_LENGTH 100
#define MAX_LINE_LENGTH 1000
#define MAX_FILE_SIZE 1000000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int CompareWords(const void *a, const void *b) {
    WordCount *wordA = (WordCount *)a;
    WordCount *wordB = (WordCount *)b;
    return strcmp(wordA->word, wordB->word);
}

void WordCountInit(WordCount *wordCount) {
    strcpy(wordCount->word, "");
    wordCount->count = 0;
}

void WordCountAdd(WordCount *wordCount, char *word) {
    if (strlen(word) > MAX_WORD_LENGTH) {
        fprintf(stderr, "Error: Word is too long.\n");
        exit(1);
    }
    if (wordCount->count >= MAX_FILE_SIZE) {
        fprintf(stderr, "Error: File is too large.\n");
        exit(1);
    }
    strcpy(wordCount->word, word);
    wordCount->count++;
}

void WordCountSort(WordCount *wordCounts, int count) {
    qsort(wordCounts, count, sizeof(WordCount), CompareWords);
}

void WordCountPrint(WordCount *wordCounts, int count) {
    for (int i = 0; i < count; i++) {
        printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        exit(1);
    }
    FILE *file;
    file = fopen(argv[1], "r");
    if (file == NULL) {
        fprintf(stderr, "Error: Could not open file.\n");
        exit(1);
    }
    char line[MAX_LINE_LENGTH];
    WordCount wordCounts[MAX_FILE_SIZE];
    int numWords = 0;
    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        char *word = strtok(line, " \t\r\n\f\v.,!?;:\"'`[]{}()<>");
        while (word!= NULL) {
            WordCountInit(&wordCounts[numWords]);
            WordCountAdd(&wordCounts[numWords], word);
            word = strtok(NULL, " \t\r\n\f\v.,!?;:\"'`[]{}()<>");
            numWords++;
            if (numWords >= MAX_FILE_SIZE) {
                break;
            }
        }
    }
    fclose(file);
    WordCountSort(wordCounts, numWords);
    WordCountPrint(wordCounts, numWords);
    return 0;
}