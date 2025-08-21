//Falcon-180B DATASET v1.0 Category: Ebook reader ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFrequency;

int compareWords(const void* a, const void* b) {
    const WordFrequency* wordA = (const WordFrequency*)a;
    const WordFrequency* wordB = (const WordFrequency*)b;

    return strcmp(wordA->word, wordB->word);
}

void printWordFrequencies(WordFrequency* frequencies, int numFrequencies) {
    qsort(frequencies, numFrequencies, sizeof(WordFrequency), compareWords);

    for (int i = 0; i < numFrequencies; i++) {
        printf("%-20s %d\n", frequencies[i].word, frequencies[i].count);
    }
}

int main() {
    FILE* file = fopen("example.txt", "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    char line[MAX_WORD_LENGTH];
    WordFrequency frequencies[MAX_WORDS];
    int numFrequencies = 0;

    while (fgets(line, MAX_WORD_LENGTH, file)!= NULL) {
        char* word = strtok(line, ",.?!;:");
        while (word!= NULL) {
            int index = 0;
            while (index < numFrequencies && strcmp(frequencies[index].word, word)!= 0) {
                index++;
            }

            if (index == numFrequencies) {
                if (numFrequencies >= MAX_WORDS) {
                    printf("Too many unique words.\n");
                    return 1;
                }

                strcpy(frequencies[numFrequencies].word, word);
                frequencies[numFrequencies].count = 1;
                numFrequencies++;
            } else {
                frequencies[index].count++;
            }

            word = strtok(NULL, ",.?!;:");
        }
    }

    printWordFrequencies(frequencies, numFrequencies);

    fclose(file);

    return 0;
}