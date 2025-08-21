//Falcon-180B DATASET v1.0 Category: Text Summarizer ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_LINE_LENGTH 500
#define MAX_WORD_LENGTH 50
#define MAX_SENTENCE_LENGTH 100

struct Word {
    char word[MAX_WORD_LENGTH];
    int count;
};

struct Sentence {
    char sentence[MAX_SENTENCE_LENGTH];
    int length;
};

void readFile(FILE *file, struct Word *wordArray, int *wordCount) {
    char line[MAX_LINE_LENGTH];
    char word[MAX_WORD_LENGTH];
    int lineCount = 0;
    int wordCountTemp = 0;

    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        lineCount++;
        char *token = strtok(line, ",.?!;:");
        while (token!= NULL) {
            strcpy(word, token);
            for (int i = 0; i < strlen(word); i++) {
                if (!isalpha(word[i])) {
                    word[i] = '\0';
                }
            }
            int index = 0;
            while (index < *wordCount && strcmp(wordArray[index].word, word)!= 0) {
                index++;
            }
            if (index == *wordCount) {
                strcpy(wordArray[index].word, word);
                wordArray[index].count = 1;
                (*wordCount)++;
            } else {
                wordArray[index].count++;
            }
            token = strtok(NULL, ",.?!;:");
        }
    }
}

void printWords(struct Word *wordArray, int wordCount) {
    for (int i = 0; i < wordCount; i++) {
        printf("%s - %d\n", wordArray[i].word, wordArray[i].count);
    }
}

void generateSummary(struct Sentence *sentenceArray, int sentenceCount, int maxSentenceLength) {
    printf("Summary:\n");
    for (int i = 0; i < sentenceCount; i++) {
        if (sentenceArray[i].length > maxSentenceLength) {
            printf("%s...\n", sentenceArray[i].sentence);
        } else {
            printf("%s\n", sentenceArray[i].sentence);
        }
    }
}

int main() {
    FILE *file;
    struct Word wordArray[1000];
    int wordCount = 0;
    struct Sentence sentenceArray[100];
    int sentenceCount = 0;

    file = fopen("example.txt", "r");

    if (file == NULL) {
        printf("Error: Could not open file.\n");
        exit(1);
    }

    readFile(file, wordArray, &wordCount);

    for (int i = 0; i < wordCount; i++) {
        strcpy(sentenceArray[sentenceCount].sentence, wordArray[i].word);
        sentenceArray[sentenceCount].length = strlen(sentenceArray[sentenceCount].sentence);
        sentenceCount++;
    }

    fclose(file);

    printWords(wordArray, wordCount);
    generateSummary(sentenceArray, sentenceCount, MAX_SENTENCE_LENGTH);

    return 0;
}