//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORDS 1000000

typedef struct {
    char *word;
    int frequency;
} WordFrequency;

int compareWords(const void *a, const void *b) {
    const WordFrequency *word1 = a;
    const WordFrequency *word2 = b;
    return strcmp(word1->word, word2->word);
}

void printFrequencies(WordFrequency *wordFrequencies, int numWords) {
    qsort(wordFrequencies, numWords, sizeof(WordFrequency), compareWords);
    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", wordFrequencies[i].word, wordFrequencies[i].frequency);
    }
}

int main() {
    FILE *file;
    char ch;
    char word[100];
    int numWords = 0;
    WordFrequency *wordFrequencies = malloc(MAX_WORDS * sizeof(WordFrequency));
    if (wordFrequencies == NULL) {
        printf("Error: could not allocate memory for word frequencies.\n");
        return 1;
    }
    memset(wordFrequencies, 0, MAX_WORDS * sizeof(WordFrequency));
    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error: could not open input file.\n");
        return 1;
    }
    while ((ch = fgetc(file))!= EOF) {
        if (isalpha(ch)) {
            word[0] = tolower(ch);
            int wordLength = 1;
            while ((ch = fgetc(file))!= EOF && isalpha(ch)) {
                word[wordLength++] = tolower(ch);
            }
            word[wordLength] = '\0';
            if (wordLength > 0) {
                int index = hash(word);
                if (index >= 0 && index < MAX_WORDS) {
                    wordFrequencies[index].frequency++;
                }
                numWords++;
            }
        }
    }
    fclose(file);
    printFrequencies(wordFrequencies, numWords);
    free(wordFrequencies);
    return 0;
}

int hash(char *word) {
    int hashValue = 0;
    int length = strlen(word);
    for (int i = 0; i < length; i++) {
        hashValue = (hashValue * 31 + word[i]) % MAX_WORDS;
    }
    return hashValue;
}