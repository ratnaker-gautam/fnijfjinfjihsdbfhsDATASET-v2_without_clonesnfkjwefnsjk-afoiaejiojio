//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORDS 1000000
#define MAX_WORD_LENGTH 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} WordFrequency;

int compareWords(const void *a, const void *b) {
    const WordFrequency *wordA = a;
    const WordFrequency *wordB = b;

    return strcmp(wordA->word, wordB->word);
}

int main(int argc, char *argv[]) {
    FILE *file;
    char line[1024];
    char word[MAX_WORD_LENGTH];
    int wordLength;
    WordFrequency *wordFrequencyTable;
    int numWords;

    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file: %s\n", argv[1]);
        return 1;
    }

    wordFrequencyTable = malloc(MAX_WORDS * sizeof(WordFrequency));
    if (wordFrequencyTable == NULL) {
        printf("Error allocating memory for word frequency table\n");
        fclose(file);
        return 1;
    }

    numWords = 0;
    while (fgets(line, sizeof(line), file)!= NULL) {
        char *token = strtok(line, ",.?!;:");
        while (token!= NULL) {
            wordLength = strlen(token);
            if (wordLength > MAX_WORD_LENGTH) {
                wordLength = MAX_WORD_LENGTH;
            }
            strncpy(word, token, wordLength);
            word[wordLength] = '\0';
            convertToLowercase(word);

            WordFrequency *wordEntry = bsearch(word, wordFrequencyTable, numWords, sizeof(WordFrequency), compareWords);
            if (wordEntry == NULL) {
                if (numWords >= MAX_WORDS) {
                    printf("Error: maximum number of words reached\n");
                    fclose(file);
                    free(wordFrequencyTable);
                    return 1;
                }
                strcpy(wordEntry->word, word);
                wordEntry->frequency = 1;
                numWords++;
            } else {
                wordEntry->frequency++;
            }

            token = strtok(NULL, ",.?!;:");
        }
    }

    fclose(file);

    qsort(wordFrequencyTable, numWords, sizeof(WordFrequency), compareWords);

    printf("Word\tFrequency\n");
    for (int i = 0; i < numWords; i++) {
        printf("%s\t%d\n", wordFrequencyTable[i].word, wordFrequencyTable[i].frequency);
    }

    free(wordFrequencyTable);

    return 0;
}

void convertToLowercase(char *word) {
    for (int i = 0; i < strlen(word); i++) {
        if (isalpha(word[i])) {
            word[i] = tolower(word[i]);
        }
    }
}