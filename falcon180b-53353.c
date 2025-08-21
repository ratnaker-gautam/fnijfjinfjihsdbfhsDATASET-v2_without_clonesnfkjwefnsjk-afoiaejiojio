//Falcon-180B DATASET v1.0 Category: Educational ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

typedef struct {
    char *word;
    int frequency;
} WordFrequency;

int compareWords(const void *a, const void *b) {
    WordFrequency *word1 = (WordFrequency *)a;
    WordFrequency *word2 = (WordFrequency *)b;

    return strcmp(word1->word, word2->word);
}

int main() {
    FILE *inputFile;
    char *line = NULL;
    size_t lineSize = 0;
    char *word = NULL;
    size_t wordSize = 0;
    char *inputFileName = "input.txt";
    int wordCount = 0;
    WordFrequency *wordFrequencies = NULL;

    inputFile = fopen(inputFileName, "r");

    if (inputFile == NULL) {
        printf("Error: Could not open input file.\n");
        exit(1);
    }

    wordFrequencies = (WordFrequency *)malloc(MAX_WORDS * sizeof(WordFrequency));

    while ((getline(&line, &lineSize, inputFile))!= -1) {
        word = strtok(line, ",.?!;:");

        while (word!= NULL) {
            wordSize = strlen(word);

            if (wordSize > MAX_WORD_LENGTH) {
                wordSize = MAX_WORD_LENGTH;
            }

            strncpy(word, word, wordSize);
            word[wordSize] = '\0';

            wordCount++;

            WordFrequency *wordFrequency = (WordFrequency *)bsearch(word, wordFrequencies, wordCount, sizeof(WordFrequency), compareWords);

            if (wordFrequency == NULL) {
                wordFrequencies = (WordFrequency *)realloc(wordFrequencies, (wordCount + 1) * sizeof(WordFrequency));
                wordFrequency = &wordFrequencies[wordCount];
                strncpy(wordFrequency->word, word, MAX_WORD_LENGTH);
                wordFrequency->word[MAX_WORD_LENGTH] = '\0';
                wordFrequency->frequency = 1;
            } else {
                wordFrequency->frequency++;
            }

            word = strtok(NULL, ",.?!;:");
        }
    }

    fclose(inputFile);

    qsort(wordFrequencies, wordCount, sizeof(WordFrequency), compareWords);

    for (int i = 0; i < wordCount; i++) {
        printf("%s: %d\n", wordFrequencies[i].word, wordFrequencies[i].frequency);
    }

    free(wordFrequencies);
    free(line);

    return 0;
}