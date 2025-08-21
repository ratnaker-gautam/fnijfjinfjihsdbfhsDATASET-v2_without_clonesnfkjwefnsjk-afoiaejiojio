//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <time.h>
#include <math.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} WordFrequency;

void generateRandomString(char* str, int length) {
    const char alphanumerics[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789";
    for (int i = 0; i < length; ++i) {
        str[i] = alphanumerics[rand() % (sizeof(alphanumerics) - 1)];
    }
    str[length] = '\0';
}

int compareStrings(const void* a, const void* b) {
    return strcmp(*(char**)a, *(char**)b);
}

int main() {
    FILE* inputFile = fopen("input.txt", "r");
    if (inputFile == NULL) {
        printf("Error opening input file.\n");
        return 1;
    }

    char line[MAX_WORD_LENGTH];
    WordFrequency words[MAX_WORDS];
    int numWords = 0;

    while (fgets(line, sizeof(line), inputFile)!= NULL) {
        char* word = strtok(line, ",.?!;:");
        while (word!= NULL) {
            int index = 0;
            while (index < numWords && strcmp(words[index].word, word)!= 0) {
                ++index;
            }
            if (index == numWords) {
                if (numWords >= MAX_WORDS) {
                    printf("Error: Too many unique words.\n");
                    return 1;
                }
                strcpy(words[numWords].word, word);
                words[numWords].frequency = 1;
                ++numWords;
            } else {
                ++words[index].frequency;
            }
            word = strtok(NULL, ",.?!;:");
        }
    }

    fclose(inputFile);

    qsort(words, numWords, sizeof(WordFrequency), compareStrings);

    printf("Word frequencies:\n");
    for (int i = 0; i < numWords; ++i) {
        printf("%s: %d\n", words[i].word, words[i].frequency);
    }

    return 0;
}