//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 20

struct WordFrequency {
    char word[MAX_WORD_LENGTH];
    int frequency;
};

int compareWords(const void *a, const void *b) {
    struct WordFrequency *word1 = (struct WordFrequency *)a;
    struct WordFrequency *word2 = (struct WordFrequency *)b;

    return strcmp(word1->word, word2->word);
}

void printWordFrequency(struct WordFrequency *wordFrequency, int numWords) {
    qsort(wordFrequency, numWords, sizeof(struct WordFrequency), compareWords);

    for (int i = 0; i < numWords; i++) {
        printf("%-20s %d\n", wordFrequency[i].word, wordFrequency[i].frequency);
    }
}

int main() {
    FILE *file;
    char line[1000];
    char word[MAX_WORD_LENGTH];
    int wordLength;
    int numWords = 0;

    struct WordFrequency wordFrequency[MAX_WORDS];

    file = fopen("romeo_and_juliet.txt", "r");

    if (file == NULL) {
        printf("Error: could not open file.\n");
        return 1;
    }

    while (fgets(line, sizeof(line), file)!= NULL) {
        char *token = strtok(line, ",.!?;:\"'");

        while (token!= NULL) {
            wordLength = strlen(token);

            if (wordLength > MAX_WORD_LENGTH) {
                wordLength = MAX_WORD_LENGTH;
            }

            strncpy(word, token, wordLength);
            word[wordLength] = '\0';

            for (int i = 0; i < numWords; i++) {
                if (strcmp(wordFrequency[i].word, word) == 0) {
                    wordFrequency[i].frequency++;
                    break;
                }
            }

            if (numWords >= MAX_WORDS) {
                break;
            }

            strcpy(wordFrequency[numWords].word, word);
            wordFrequency[numWords].frequency = 1;
            numWords++;

            token = strtok(NULL, ",.!?;:\"'");
        }
    }

    fclose(file);

    printWordFrequency(wordFrequency, numWords);

    return 0;
}