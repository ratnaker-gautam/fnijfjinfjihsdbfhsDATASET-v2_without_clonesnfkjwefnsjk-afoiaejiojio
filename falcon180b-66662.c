//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define WORD_LENGTH_MAX 100

typedef struct {
    char word[WORD_LENGTH_MAX];
    int frequency;
} WordFrequency;

int compareWords(const void* a, const void* b) {
    WordFrequency* wordA = (WordFrequency*)a;
    WordFrequency* wordB = (WordFrequency*)b;
    return strcmp(wordA->word, wordB->word);
}

void readFile(FILE* file, char* buffer, int maxLength) {
    int length = 0;
    char c;
    while ((c = fgetc(file))!= EOF) {
        if (length >= maxLength) {
            break;
        }
        if (isalpha(c)) {
            buffer[length++] = tolower(c);
        }
    }
    buffer[length] = '\0';
}

int main() {
    FILE* file;
    char buffer[WORD_LENGTH_MAX];
    WordFrequency words[MAX_WORDS];
    int numWords = 0;

    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error opening file\n");
        exit(1);
    }

    while (numWords < MAX_WORDS && fgets(buffer, WORD_LENGTH_MAX, file)!= NULL) {
        readFile(file, buffer, WORD_LENGTH_MAX);
        for (int i = 0; i < numWords; i++) {
            if (strcmp(words[i].word, buffer) == 0) {
                words[i].frequency++;
                break;
            }
        }
        if (numWords < MAX_WORDS) {
            strcpy(words[numWords].word, buffer);
            words[numWords].frequency = 1;
            numWords++;
        }
    }

    fclose(file);

    qsort(words, numWords, sizeof(WordFrequency), compareWords);

    printf("Word\tFrequency\n");
    for (int i = 0; i < numWords; i++) {
        printf("%s\t%d\n", words[i].word, words[i].frequency);
    }

    return 0;
}