//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: grateful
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

int compareWords(const void *a, const void *b) {
    const WordFrequency *wordA = a;
    const WordFrequency *wordB = b;

    return strcmp(wordA->word, wordB->word);
}

int main() {
    FILE *inputFile;
    char line[MAX_WORD_LENGTH];
    char word[MAX_WORD_LENGTH];
    WordFrequency words[MAX_WORDS];
    int numWords = 0;

    inputFile = fopen("input.txt", "r");

    if (inputFile == NULL) {
        printf("Error opening input file.\n");
        return 1;
    }

    while (fgets(line, MAX_WORD_LENGTH, inputFile)!= NULL) {
        int i = 0;
        while (i < strlen(line)) {
            if (isalpha(line[i])) {
                strncpy(word, &line[i], MAX_WORD_LENGTH);
                word[strcspn(word, " \n\t\r")] = '\0';
                int found = 0;
                for (int j = 0; j < numWords; j++) {
                    if (strcmp(words[j].word, word) == 0) {
                        words[j].count++;
                        found = 1;
                        break;
                    }
                }
                if (!found) {
                    strcpy(words[numWords].word, word);
                    words[numWords].count = 1;
                    numWords++;
                }
            }
            i++;
        }
    }

    fclose(inputFile);

    qsort(words, numWords, sizeof(WordFrequency), compareWords);

    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}