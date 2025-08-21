//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORD_LENGTH 50
#define MAX_WORD_COUNT 1000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int compare(const void* a, const void* b) {
    WordCount* wc1 = (WordCount*)a;
    WordCount* wc2 = (WordCount*)b;

    if (wc1->count > wc2->count) {
        return -1;
    } else if (wc1->count < wc2->count) {
        return 1;
    } else {
        return 0;
    }
}

int main(int argc, char* argv[]) {
    FILE* inputFile;
    char line[1000];
    char word[MAX_WORD_LENGTH];
    WordCount wordCounts[MAX_WORD_COUNT];
    int wordCount = 0;

    inputFile = fopen("input.txt", "r");

    if (inputFile == NULL) {
        printf("Error opening input file\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), inputFile)!= NULL) {
        char* token = strtok(line, ",.?!;:");
        while (token!= NULL) {
            int i = 0;
            while (isalpha(token[i]) && i < MAX_WORD_LENGTH-1) {
                word[i] = tolower(token[i]);
                i++;
            }
            word[i] = '\0';

            int found = 0;
            for (int j = 0; j < wordCount; j++) {
                if (strcmp(wordCounts[j].word, word) == 0) {
                    wordCounts[j].count++;
                    found = 1;
                    break;
                }
            }

            if (!found) {
                strcpy(wordCounts[wordCount].word, word);
                wordCounts[wordCount].count = 1;
                wordCount++;
            }

            if (wordCount >= MAX_WORD_COUNT) {
                printf("Maximum word count reached\n");
                break;
            }

            token = strtok(NULL, ",.?!;:");
        }
    }

    fclose(inputFile);

    qsort(wordCounts, wordCount, sizeof(WordCount), compare);

    printf("Word\tCount\n");
    for (int i = 0; i < wordCount; i++) {
        printf("%s\t%d\n", wordCounts[i].word, wordCounts[i].count);
    }

    return 0;
}