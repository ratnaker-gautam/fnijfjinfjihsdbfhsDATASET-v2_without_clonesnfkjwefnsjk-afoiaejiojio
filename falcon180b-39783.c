//Falcon-180B DATASET v1.0 Category: Data mining ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_DATA_SIZE 1000
#define MAX_WORD_SIZE 20

typedef struct {
    char word[MAX_WORD_SIZE];
    int frequency;
} WordFrequency;

void readData(char* filename, char* data) {
    FILE* fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("Error: could not open file %s\n", filename);
        exit(1);
    }

    char ch;
    int i = 0;
    while ((ch = fgetc(fp))!= EOF) {
        if (isalpha(ch)) {
            data[i++] = tolower(ch);
        }
    }
    data[i] = '\0';
    fclose(fp);
}

void countWords(char* data, WordFrequency* wordFrequency, int numWords) {
    char* token = strtok(data, " \t\n\r\f\v");
    while (token!= NULL) {
        int i;
        for (i = 0; i < numWords; i++) {
            if (strcmp(token, wordFrequency[i].word) == 0) {
                wordFrequency[i].frequency++;
                break;
            }
        }
        if (i == numWords) {
            WordFrequency newWord;
            strcpy(newWord.word, token);
            newWord.frequency = 1;
            wordFrequency[numWords++] = newWord;
        }
        token = strtok(NULL, " \t\n\r\f\v");
    }
}

void printWordFrequencies(WordFrequency* wordFrequency, int numWords) {
    printf("Word\tFrequency\n");
    for (int i = 0; i < numWords; i++) {
        printf("%s\t%d\n", wordFrequency[i].word, wordFrequency[i].frequency);
    }
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    char data[MAX_DATA_SIZE];
    readData(argv[1], data);

    int numWords = 0;
    WordFrequency wordFrequency[MAX_WORD_SIZE];
    countWords(data, wordFrequency, numWords);

    printWordFrequencies(wordFrequency, numWords);

    return 0;
}