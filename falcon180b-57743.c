//Falcon-180B DATASET v1.0 Category: Ebook reader ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int compareWords(const void* a, const void* b) {
    const WordCount* wordCountA = (const WordCount*)a;
    const WordCount* wordCountB = (const WordCount*)b;

    return strcmp(wordCountA->word, wordCountB->word);
}

int main(int argc, char** argv) {
    if(argc!= 2) {
        printf("Usage: %s <file_path>\n", argv[0]);
        return 1;
    }

    FILE* file = fopen(argv[1], "r");
    if(file == NULL) {
        printf("Error: could not open file.\n");
        return 1;
    }

    char* line = NULL;
    size_t lineSize = 0;

    WordCount wordCounts[MAX_WORDS];
    int numWords = 0;

    while((getline(&line, &lineSize, file))!= -1) {
        char* word = strtok(line, ",.?!;:");
        while(word!= NULL) {
            int i;
            for(i = 0; i < numWords; i++) {
                if(strcmp(wordCounts[i].word, word) == 0) {
                    wordCounts[i].count++;
                    break;
                }
            }
            if(i == numWords) {
                if(numWords >= MAX_WORDS) {
                    printf("Error: too many unique words.\n");
                    fclose(file);
                    return 1;
                }
                strcpy(wordCounts[numWords].word, word);
                wordCounts[numWords].count = 1;
                numWords++;
            }
            word = strtok(NULL, ",.?!;:");
        }
    }

    qsort(wordCounts, numWords, sizeof(WordCount), compareWords);

    for(int i = 0; i < numWords; i++) {
        printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
    }

    fclose(file);
    return 0;
}