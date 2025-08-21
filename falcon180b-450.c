//Falcon-180B DATASET v1.0 Category: Ebook reader ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_SIZE 1000
#define MAX_WORD_SIZE 50

typedef struct {
    char *word;
    int frequency;
} WordFrequency;

int compareWords(const void *a, const void *b) {
    WordFrequency *wordA = (WordFrequency *) a;
    WordFrequency *wordB = (WordFrequency *) b;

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
    char line[MAX_LINE_SIZE];
    char word[MAX_WORD_SIZE];
    int numWords = 0;
    WordFrequency wordFrequencies[1000];

    file = fopen("romeo_and_juliet.txt", "r");

    if (file == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }

    while (fgets(line, MAX_LINE_SIZE, file)!= NULL) {
        strcpy(word, "");
        numWords = 0;

        char *token = strtok(line, ",.?!;:\"'");

        while (token!= NULL) {
            if (strlen(token) > MAX_WORD_SIZE) {
                printf("Error: Word is too long.\n");
                exit(1);
            }

            strcpy(word, token);
            numWords++;

            WordFrequency *existingWord = NULL;

            for (int i = 0; i < numWords; i++) {
                if (strcmp(wordFrequencies[i].word, word) == 0) {
                    existingWord = &wordFrequencies[i];
                    break;
                }
            }

            if (existingWord == NULL) {
                if (numWords >= 1000) {
                    printf("Error: Too many words.\n");
                    exit(1);
                }

                strcpy(existingWord->word, word);
                existingWord->frequency = 1;
                numWords++;
            } else {
                existingWord->frequency++;
            }

            token = strtok(NULL, ",.?!;:\"'");
        }
    }

    fclose(file);

    printWordFrequencies(wordFrequencies, numWords);

    return 0;
}