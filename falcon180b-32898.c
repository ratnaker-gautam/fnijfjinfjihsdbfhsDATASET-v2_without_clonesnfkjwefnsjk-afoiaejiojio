//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 100000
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

int main() {
    FILE *file;
    char line[1000];
    char word[MAX_WORD_LENGTH];
    int wordLength;
    int i, j;
    WordFrequency *wordFrequencies;

    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error opening input file.\n");
        return 1;
    }

    wordFrequencies = (WordFrequency *)malloc(MAX_WORDS * sizeof(WordFrequency));
    if (wordFrequencies == NULL) {
        printf("Error allocating memory for word frequencies.\n");
        fclose(file);
        return 1;
    }

    memset(wordFrequencies, 0, MAX_WORDS * sizeof(WordFrequency));

    while (fgets(line, sizeof(line), file)!= NULL) {
        int lineLength = strlen(line);
        for (i = 0; i < lineLength; i++) {
            if (isalpha(line[i])) {
                word[0] = tolower(line[i]);
                wordLength = 1;
                while (i < lineLength && isalpha(line[i])) {
                    strncat(word, &line[i], 1);
                    i++;
                    wordLength++;
                }
                word[wordLength] = '\0';
                for (j = 0; j < MAX_WORD_LENGTH; j++) {
                    if (wordFrequencies[j].word[j] == '\0') {
                        strcpy(wordFrequencies[j].word, word);
                        wordFrequencies[j].count++;
                        break;
                    }
                }
            }
        }
    }

    qsort(wordFrequencies, MAX_WORDS, sizeof(WordFrequency), compareWords);

    printf("Word\tFrequency\n");
    for (i = 0; i < MAX_WORDS; i++) {
        if (wordFrequencies[i].word[0]!= '\0') {
            printf("%s\t%d\n", wordFrequencies[i].word, wordFrequencies[i].count);
        }
    }

    free(wordFrequencies);
    fclose(file);

    return 0;
}