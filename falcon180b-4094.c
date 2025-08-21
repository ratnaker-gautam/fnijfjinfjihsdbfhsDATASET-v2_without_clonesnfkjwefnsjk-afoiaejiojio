//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_WORDS 10000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int compareWords(const void* a, const void* b) {
    const WordCount* wordA = (const WordCount*)a;
    const WordCount* wordB = (const WordCount*)b;

    return strcmp(wordA->word, wordB->word);
}

int main(int argc, char** argv) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    FILE* file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file: %s\n", argv[1]);
        exit(1);
    }

    char line[1000];
    int lineNumber = 0;
    WordCount words[MAX_WORDS];
    int numWords = 0;

    while (fgets(line, sizeof(line), file)!= NULL) {
        lineNumber++;

        char* wordStart = line;
        char* wordEnd = strtok(line, ",.?!;:\"'");

        while (wordEnd!= NULL) {
            int wordLength = wordEnd - wordStart;

            if (wordLength > 0 && wordLength <= MAX_WORD_LENGTH) {
                strcpy(words[numWords].word, wordStart);
                words[numWords].count = 1;
                numWords++;
            }

            if (numWords >= MAX_WORDS) {
                printf("Reached maximum number of words (%d)\n", MAX_WORDS);
                break;
            }

            wordStart = wordEnd + 1;
            wordEnd = strtok(NULL, ",.?!;:\"'");
        }
    }

    qsort(words, numWords, sizeof(WordCount), compareWords);

    for (int i = 0; i < numWords; i++) {
        printf("%d. %s: %d\n", i + 1, words[i].word, words[i].count);
    }

    fclose(file);

    return 0;
}