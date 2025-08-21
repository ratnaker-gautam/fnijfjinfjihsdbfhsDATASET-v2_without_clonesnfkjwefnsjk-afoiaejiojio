//GPT-4o-mini DATASET v1.0 Category: Text processing ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 100

// Function prototypes
void processText(char *text);
void toLowerCase(char *word);
void findUniqueWords(char *text);
void countWordOccurrences(char *text);
void printWordFrequency(char words[MAX_WORDS][MAX_WORD_LENGTH], int frequency[MAX_WORDS], int uniqueWordsCount);

int main() {
    char input[MAX_LINE_LENGTH];

    printf("Enter text (end with a blank line):\n");
    char buffer[MAX_LINE_LENGTH];
    while(fgets(buffer, MAX_LINE_LENGTH, stdin) && buffer[0] != '\n') {
        strcat(input, buffer);
    }

    processText(input);
    
    return 0;
}

void processText(char *text) {
    printf("\nText Processing Results:\n");

    findUniqueWords(text);
    countWordOccurrences(text);
}

void toLowerCase(char *word) {
    for (int i = 0; word[i]; i++) {
        word[i] = tolower(word[i]);
    }
}

void findUniqueWords(char *text) {
    char words[MAX_WORDS][MAX_WORD_LENGTH];
    int uniqueWordsCount = 0;

    char *token = strtok(text, " .,!?;\n");
    while (token != NULL) {
        toLowerCase(token);
        int isUnique = 1;
        for (int i = 0; i < uniqueWordsCount; i++) {
            if (strcmp(words[i], token) == 0) {
                isUnique = 0;
                break;
            }
        }
        if (isUnique && uniqueWordsCount < MAX_WORDS) {
            strcpy(words[uniqueWordsCount], token);
            uniqueWordsCount++;
        }
        token = strtok(NULL, " .,!?;\n");
    }

    printf("Unique words found (%d):\n", uniqueWordsCount);
    for (int i = 0; i < uniqueWordsCount; i++) {
        printf("%s\n", words[i]);
    }
}

void countWordOccurrences(char *text) {
    char words[MAX_WORDS][MAX_WORD_LENGTH];
    int frequency[MAX_WORDS] = {0};
    int uniqueWordsCount = 0;

    char *token = strtok(text, " .,!?;\n");
    while (token != NULL) {
        toLowerCase(token);
        int index = -1;
        for (int i = 0; i < uniqueWordsCount; i++) {
            if (strcmp(words[i], token) == 0) {
                index = i;
                break;
            }
        }
        if (index == -1) {
            if (uniqueWordsCount < MAX_WORDS) {
                strcpy(words[uniqueWordsCount], token);
                frequency[uniqueWordsCount] = 1;
                uniqueWordsCount++;
            }
        } else {
            frequency[index]++;
        }
        token = strtok(NULL, " .,!?;\n");
    }

    printWordFrequency(words, frequency, uniqueWordsCount);
}

void printWordFrequency(char words[MAX_WORDS][MAX_WORD_LENGTH], int frequency[MAX_WORDS], int uniqueWordsCount) {
    printf("\nWord Frequencies:\n");
    for (int i = 0; i < uniqueWordsCount; i++) {
        printf("%s: %d\n", words[i], frequency[i]);
    }
}