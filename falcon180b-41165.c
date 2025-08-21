//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 20

struct WordFrequency {
    char word[MAX_WORD_LENGTH];
    int frequency;
};

int compareWords(const void* a, const void* b) {
    struct WordFrequency* w1 = (struct WordFrequency*)a;
    struct WordFrequency* w2 = (struct WordFrequency*)b;

    return strcmp(w1->word, w2->word);
}

void printWordFrequencies(struct WordFrequency* wordFrequencies, int numWords) {
    qsort(wordFrequencies, numWords, sizeof(struct WordFrequency), compareWords);

    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", wordFrequencies[i].word, wordFrequencies[i].frequency);
    }
}

int main() {
    FILE* inputFile;
    char line[1000];
    char word[MAX_WORD_LENGTH];
    int wordLength;
    int numWords = 0;

    inputFile = fopen("input.txt", "r");

    if (inputFile == NULL) {
        printf("Error: could not open input file.\n");
        return 1;
    }

    struct WordFrequency wordFrequencies[MAX_WORDS];

    while (fgets(line, sizeof(line), inputFile)!= NULL) {
        line[strcspn(line, "\n")] = '\0'; // remove newline character

        char* token = strtok(line, ",.!?;:\"'`[]{}()<>");

        while (token!= NULL) {
            wordLength = strlen(token);

            if (wordLength > MAX_WORD_LENGTH) {
                wordLength = MAX_WORD_LENGTH;
            }

            strncpy(word, token, wordLength);
            word[wordLength] = '\0';

            int wordIndex = 0;

            while (wordFrequencies[wordIndex].word[0]!= '\0') {
                if (strcmp(word, wordFrequencies[wordIndex].word) == 0) {
                    wordFrequencies[wordIndex].frequency++;
                    break;
                }

                wordIndex++;
            }

            if (wordFrequencies[wordIndex].word[0] == '\0') {
                strncpy(wordFrequencies[wordIndex].word, word, MAX_WORD_LENGTH);
                wordFrequencies[wordIndex].frequency = 1;
                numWords++;
            }

            token = strtok(NULL, ",.!?;:\"'`[]{}()<>");
        }
    }

    fclose(inputFile);

    printWordFrequencies(wordFrequencies, numWords);

    return 0;
}