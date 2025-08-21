//Falcon-180B DATASET v1.0 Category: Text processing ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 5000
#define MAX_WORD_LENGTH 50

struct wordFrequency {
    char word[MAX_WORD_LENGTH];
    int frequency;
};

int compareWords(const void *a, const void *b) {
    struct wordFrequency *wordA = (struct wordFrequency *)a;
    struct wordFrequency *wordB = (struct wordFrequency *)b;

    return strcmp(wordA->word, wordB->word);
}

void printWordFrequencies(struct wordFrequency *wordFrequencies, int numWords) {
    qsort(wordFrequencies, numWords, sizeof(struct wordFrequency), compareWords);

    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", wordFrequencies[i].word, wordFrequencies[i].frequency);
    }
}

int main() {
    FILE *file;
    char line[1000];
    char word[MAX_WORD_LENGTH];
    int wordLength;
    struct wordFrequency wordFrequencies[MAX_WORDS];
    int numWords = 0;

    file = fopen("input.txt", "r");

    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    while (fgets(line, sizeof(line), file)!= NULL) {
        int inWord = 0;
        for (int i = 0; i < strlen(line); i++) {
            if (isalpha(line[i])) {
                inWord = 1;
            } else if (inWord) {
                inWord = 0;

                if (wordLength > 0) {
                    strcpy(wordFrequencies[numWords].word, word);
                    wordFrequencies[numWords].frequency = 1;
                    numWords++;
                }

                word[0] = '\0';
                wordLength = 0;
            }

            if (inWord) {
                if (wordLength >= MAX_WORD_LENGTH - 1) {
                    printf("Error: Word is too long.\n");
                    fclose(file);
                    return 1;
                }

                strncat(word, &line[i], 1);
                wordLength++;
            }
        }

        if (inWord && wordLength > 0) {
            strcpy(wordFrequencies[numWords].word, word);
            wordFrequencies[numWords].frequency = 1;
            numWords++;
        }
    }

    fclose(file);

    printWordFrequencies(wordFrequencies, numWords);

    return 0;
}