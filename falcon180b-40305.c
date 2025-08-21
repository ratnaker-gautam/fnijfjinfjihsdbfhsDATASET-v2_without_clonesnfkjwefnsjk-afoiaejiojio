//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: multivariable
#include<stdio.h>
#include<stdlib.h>
#include<ctype.h>
#include<string.h>
#include<stdbool.h>

#define MAX_WORD_LENGTH 100
#define MAX_NUM_WORDS 1000

// Structure for each word and its frequency
typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} WordFrequency;

// Function to compare two strings (case insensitive)
int compareStrings(char* str1, char* str2) {
    int i = 0;
    while (tolower(str1[i]) == tolower(str2[i])) {
        i++;
    }
    return tolower(str1[i]) - tolower(str2[i]);
}

// Function to insert a word into the array of words (sorted by frequency)
void insertWord(WordFrequency words[], int numWords, char* newWord) {
    int i = 0;
    while (i < numWords && compareStrings(newWord, words[i].word) > 0) {
        i++;
    }
    for (int j = numWords - 1; j >= i; j--) {
        strcpy(words[j].word, words[j - 1].word);
        words[j].frequency = words[j - 1].frequency;
    }
    strcpy(words[i].word, newWord);
    words[i].frequency = 1;
    numWords++;
}

// Function to print the array of words (sorted by frequency)
void printWords(WordFrequency words[], int numWords) {
    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].frequency);
    }
}

int main() {
    FILE* inputFile;
    char line[MAX_WORD_LENGTH];
    char word[MAX_WORD_LENGTH];
    inputFile = fopen("input.txt", "r");
    if (inputFile == NULL) {
        printf("Error opening input file.\n");
        exit(1);
    }
    int numWords = 0;
    WordFrequency words[MAX_NUM_WORDS];
    while (fgets(line, MAX_WORD_LENGTH, inputFile)!= NULL) {
        char* token = strtok(line, ",.?!;:");
        while (token!= NULL) {
            int wordLength = strlen(token);
            if (wordLength > MAX_WORD_LENGTH - 1) {
                wordLength = MAX_WORD_LENGTH - 1;
            }
            strncpy(word, token, wordLength);
            word[wordLength] = '\0';
            insertWord(words, numWords, word);
            numWords++;
            token = strtok(NULL, ",.?!;:");
        }
    }
    fclose(inputFile);
    printWords(words, numWords);
    return 0;
}