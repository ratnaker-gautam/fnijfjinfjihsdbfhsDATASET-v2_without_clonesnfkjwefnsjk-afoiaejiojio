//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: beginner-friendly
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
    WordFrequency *wordA = (WordFrequency *)a;
    WordFrequency *wordB = (WordFrequency *)b;
    return strcmp(wordA->word, wordB->word);
}

void printWordFrequency(WordFrequency *wordFrequencies, int numWords) {
    qsort(wordFrequencies, numWords, sizeof(WordFrequency), compareWords);
    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", wordFrequencies[i].word, wordFrequencies[i].count);
    }
}

int main() {
    FILE *file;
    char line[MAX_WORD_LENGTH];
    char word[MAX_WORD_LENGTH];
    WordFrequency wordFrequencies[MAX_WORDS];
    int numWords = 0;

    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    while (fgets(line, MAX_WORD_LENGTH, file)!= NULL) {
        int wordLength = strlen(line);
        for (int i = 0; i < wordLength; i++) {
            if (isalpha(line[i])) {
                strncpy(word, &line[i], MAX_WORD_LENGTH);
                word[strcspn(word, " \n\t\r")] = '\0';
                for (int j = 0; j < numWords; j++) {
                    if (strcmp(wordFrequencies[j].word, word) == 0) {
                        wordFrequencies[j].count++;
                        break;
                    }
                }
                if (numWords >= MAX_WORDS) {
                    printf("Too many unique words.\n");
                    fclose(file);
                    return 1;
                }
                strcpy(wordFrequencies[numWords].word, word);
                wordFrequencies[numWords].count = 1;
                numWords++;
            }
        }
    }

    fclose(file);
    printWordFrequency(wordFrequencies, numWords);

    return 0;
}