//Falcon-180B DATASET v1.0 Category: Ebook reader ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 20

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFrequency;

int compareWords(const void *a, const void *b) {
    const WordFrequency *wordA = (const WordFrequency *)a;
    const WordFrequency *wordB = (const WordFrequency *)b;
    return strcmp(wordA->word, wordB->word);
}

void printWordFrequencies(WordFrequency *wordFrequencies, int numWords) {
    qsort(wordFrequencies, numWords, sizeof(WordFrequency), compareWords);
    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", wordFrequencies[i].word, wordFrequencies[i].count);
    }
}

int main() {
    FILE *file;
    char line[MAX_WORD_LENGTH];
    WordFrequency wordFrequencies[MAX_WORDS];
    int numWords = 0;

    file = fopen("example.txt", "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }

    while (fgets(line, MAX_WORD_LENGTH, file)!= NULL) {
        char *word = strtok(line, ",.!?;:");
        while (word!= NULL) {
            int index = 0;
            while (index < numWords && strcmp(wordFrequencies[index].word, word)!= 0) {
                index++;
            }
            if (index == numWords) {
                if (numWords == MAX_WORDS) {
                    printf("Too many unique words.\n");
                    exit(1);
                }
                strcpy(wordFrequencies[numWords].word, word);
                wordFrequencies[numWords].count = 1;
                numWords++;
            } else {
                wordFrequencies[index].count++;
            }
            word = strtok(NULL, ",.!?;:");
        }
    }

    printWordFrequencies(wordFrequencies, numWords);

    fclose(file);
    return 0;
}