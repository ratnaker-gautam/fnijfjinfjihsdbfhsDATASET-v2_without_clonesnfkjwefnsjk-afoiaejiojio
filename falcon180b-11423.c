//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

typedef struct {
    char *word;
    int frequency;
} WordFrequency;

bool compareWords(const void *a, const void *b) {
    return strcmp(*(char **)a, *(char **)b);
}

void printWordFrequency(WordFrequency *wordFrequency, int size) {
    qsort(wordFrequency, size, sizeof(WordFrequency), compareWords);

    for (int i = 0; i < size; i++) {
        printf("%s: %d\n", wordFrequency[i].word, wordFrequency[i].frequency);
    }
}

int main() {
    FILE *file;
    char line[100];
    char *word;
    int wordCount = 0;
    int wordFrequency[26] = {0};
    WordFrequency wordFrequencyArray[100];
    int wordFrequencyArraySize = 0;

    file = fopen("input.txt", "r");

    if (file == NULL) {
        printf("Error opening file!\n");
        return 1;
    }

    while (fgets(line, sizeof(line), file)!= NULL) {
        word = strtok(line, ",.?!;:");

        while (word!= NULL) {
            wordCount++;

            if (isalpha(word[0])) {
                word = tolower(word);

                for (int i = 0; i < strlen(word); i++) {
                    if (isalpha(word[i])) {
                        wordFrequency[word[i] - 'a']++;
                    }
                }
            }

            word = strtok(NULL, ",.?!;:");
        }
    }

    fclose(file);

    for (int i = 0; i < 26; i++) {
        if (wordFrequency[i] > 0) {
            wordFrequencyArray[wordFrequencyArraySize++] = (WordFrequency) {
               .word = (char *) malloc(2),
               .frequency = wordFrequency[i]
            };

            strcpy(wordFrequencyArray[wordFrequencyArraySize - 1].word, (char) (i + 'a'));
        }
    }

    printWordFrequency(wordFrequencyArray, wordFrequencyArraySize);

    for (int i = 0; i < wordFrequencyArraySize; i++) {
        free(wordFrequencyArray[i].word);
    }

    return 0;
}