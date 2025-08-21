//Falcon-180B DATASET v1.0 Category: Text processing ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_LINE_LENGTH 1000
#define MAX_NUM_WORDS 1000

// Function to count the number of words in a line of text
int countWords(char* line) {
    int count = 0;
    char* word = strtok(line, " ");
    while (word!= NULL) {
        count++;
        word = strtok(NULL, " ");
    }
    return count;
}

// Function to store words in an array
void storeWords(char* line, char words[MAX_NUM_WORDS][MAX_WORD_LENGTH]) {
    int count = 0;
    char* word = strtok(line, " ");
    while (word!= NULL && count < MAX_NUM_WORDS) {
        strcpy(words[count], word);
        count++;
        word = strtok(NULL, " ");
    }
}

// Function to print the stored words
void printWords(char words[MAX_NUM_WORDS][MAX_WORD_LENGTH], int numWords) {
    for (int i = 0; i < numWords; i++) {
        printf("%s ", words[i]);
    }
    printf("\n");
}

// Function to process a line of text
void processLine(char line[MAX_LINE_LENGTH], char words[MAX_NUM_WORDS][MAX_WORD_LENGTH]) {
    int numWords = countWords(line);
    storeWords(line, words);
    printWords(words, numWords);
}

int main() {
    char line[MAX_LINE_LENGTH];
    char words[MAX_NUM_WORDS][MAX_WORD_LENGTH];

    while (fgets(line, MAX_LINE_LENGTH, stdin)!= NULL) {
        processLine(line, words);
    }

    return 0;
}