//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: thoughtful
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 50

// structure to store word and its frequency
typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} WordFrequency;

// function to compare two strings (case insensitive)
int compareStrings(const char* str1, const char* str2) {
    int len1 = strlen(str1);
    int len2 = strlen(str2);
    int minLen = len1 < len2? len1 : len2;

    for (int i = 0; i < minLen; i++) {
        if (tolower(str1[i])!= tolower(str2[i])) {
            return 0;
        }
    }

    return 1;
}

// function to add word to the array of words
void addWord(WordFrequency* words, int numWords, const char* word) {
    int i;
    for (i = 0; i < numWords; i++) {
        if (compareStrings(words[i].word, word)) {
            words[i].frequency++;
            return;
        }
    }

    if (numWords >= MAX_WORDS) {
        printf("Error: Maximum number of words reached.\n");
        exit(1);
    }

    strcpy(words[numWords].word, word);
    words[numWords].frequency = 1;
    numWords++;
}

// function to print the word frequency table
void printFrequencyTable(WordFrequency* words, int numWords) {
    printf("Word\t\tFrequency\n");
    printf("-------------------------\n");

    for (int i = 0; i < numWords; i++) {
        printf("%s\t\t%d\n", words[i].word, words[i].frequency);
    }
}

// main function
int main() {
    FILE* inputFile;
    char line[MAX_WORD_LENGTH];
    WordFrequency words[MAX_WORDS];
    int numWords = 0;

    // open input file
    inputFile = fopen("input.txt", "r");
    if (inputFile == NULL) {
        printf("Error: Could not open input file.\n");
        exit(1);
    }

    // read input file and count word frequencies
    while (fgets(line, MAX_WORD_LENGTH, inputFile)!= NULL) {
        char* word = strtok(line, ",.!?;:\"'");
        while (word!= NULL) {
            addWord(words, numWords, word);
            word = strtok(NULL, ",.!?;:\"'");
        }
    }

    // print word frequency table
    printFrequencyTable(words, numWords);

    // close input file
    fclose(inputFile);

    return 0;
}