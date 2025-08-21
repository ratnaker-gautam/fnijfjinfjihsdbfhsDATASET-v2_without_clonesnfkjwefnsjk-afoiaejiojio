//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORD_LENGTH 100
#define MAX_WORD_COUNT 1000

// Struct to hold word and frequency
typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} WordFrequency;

// Function to split string into words
void splitString(char* str, WordFrequency* words) {
    char* word = strtok(str, " ");
    int i = 0;
    while (word!= NULL && i < MAX_WORD_COUNT) {
        strcpy(words[i].word, word);
        words[i].frequency = 1;
        i++;
        word = strtok(NULL, " ");
    }
}

// Function to count word frequency
void countWords(FILE* file, WordFrequency* words) {
    char line[MAX_WORD_LENGTH];
    while (fgets(line, MAX_WORD_LENGTH, file)!= NULL) {
        splitString(line, words);
    }
}

// Function to print word frequency
void printWords(WordFrequency* words) {
    for (int i = 0; i < MAX_WORD_COUNT; i++) {
        if (words[i].frequency > 0) {
            printf("%s: %d\n", words[i].word, words[i].frequency);
        }
    }
}

int main() {
    FILE* file;
    file = fopen("input.txt", "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    WordFrequency words[MAX_WORD_COUNT];
    countWords(file, words);
    fclose(file);

    printWords(words);

    return 0;
}