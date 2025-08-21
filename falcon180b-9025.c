//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: creative
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<ctype.h>

#define MAX_WORD_LENGTH 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

void initialize(WordCount wordCountTable[], int tableSize) {
    int i;
    for(i=0; i<tableSize; i++) {
        strcpy(wordCountTable[i].word, "");
        wordCountTable[i].count = 0;
    }
}

int compareWords(const void* a, const void* b) {
    return strcmp(*(char**)a, *(char**)b);
}

void countWords(FILE* file, WordCount wordCountTable[], int tableSize) {
    char word[MAX_WORD_LENGTH];
    int wordLength = 0;
    int i;

    rewind(file);

    while(fscanf(file, "%s", word)!= EOF) {
        wordLength = strlen(word);
        if(wordLength > 0) {
            for(i=0; i<tableSize; i++) {
                if(strcmp(wordCountTable[i].word, word) == 0) {
                    wordCountTable[i].count++;
                    break;
                }
            }
            if(i == tableSize) {
                strcpy(wordCountTable[i].word, word);
                wordCountTable[i].count = 1;
            }
        }
    }

    qsort(wordCountTable, tableSize, sizeof(WordCount), compareWords);
}

void printWordCounts(WordCount wordCountTable[], int tableSize) {
    int i;
    for(i=0; i<tableSize; i++) {
        if(wordCountTable[i].count > 0) {
            printf("%s: %d\n", wordCountTable[i].word, wordCountTable[i].count);
        }
    }
}

int main(int argc, char* argv[]) {
    FILE* file;
    WordCount wordCountTable[100];

    if(argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    file = fopen(argv[1], "r");
    if(file == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }

    initialize(wordCountTable, 100);
    countWords(file, wordCountTable, 100);
    printWordCounts(wordCountTable, 100);

    fclose(file);
    return 0;
}