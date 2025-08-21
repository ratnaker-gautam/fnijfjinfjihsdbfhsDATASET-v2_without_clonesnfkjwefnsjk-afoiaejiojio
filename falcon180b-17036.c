//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} WordFrequency;

int compareWords(const void *a, const void *b) {
    const WordFrequency *wordA = a;
    const WordFrequency *wordB = b;

    return strcmp(wordA->word, wordB->word);
}

void printWordFrequencies(WordFrequency *wordFrequencies, int numWords) {
    qsort(wordFrequencies, numWords, sizeof(WordFrequency), compareWords);

    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", wordFrequencies[i].word, wordFrequencies[i].frequency);
    }
}

int main() {
    FILE *file;
    char line[1000];
    char word[MAX_WORD_LENGTH];
    WordFrequency wordFrequencies[MAX_WORDS];
    int numWords = 0;

    file = fopen("input.txt", "r");

    if (file == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), file)!= NULL) {
        char *token = strtok(line, ",.?!;:");

        while (token!= NULL) {
            int length = strlen(token);

            if (length > MAX_WORD_LENGTH) {
                length = MAX_WORD_LENGTH;
            }

            strncpy(word, token, length);
            word[length] = '\0';

            for (int i = 0; i < length; i++) {
                if (!isalpha(word[i])) {
                    word[i] = '\0';
                }
            }

            int index = 0;

            while (index < numWords && strcmp(wordFrequencies[index].word, word)!= 0) {
                index++;
            }

            if (index == numWords) {
                if (numWords >= MAX_WORDS) {
                    printf("Maximum number of words reached.\n");
                    break;
                }

                strcpy(wordFrequencies[numWords].word, word);
                wordFrequencies[numWords].frequency = 1;
                numWords++;
            } else {
                wordFrequencies[index].frequency++;
            }

            token = strtok(NULL, ",.?!;:");
        }
    }

    fclose(file);

    printWordFrequencies(wordFrequencies, numWords);

    return 0;
}