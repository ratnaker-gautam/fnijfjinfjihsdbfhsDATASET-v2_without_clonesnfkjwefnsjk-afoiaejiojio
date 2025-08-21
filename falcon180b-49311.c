//Falcon-180B DATASET v1.0 Category: Ebook reader ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_SIZE 100
#define MAX_SENTENCE_SIZE 1000

typedef struct {
    char word[MAX_WORD_SIZE];
    int count;
} WordCount;

void readFile(FILE *file, char *buffer, int maxSize) {
    int ch;
    int index = 0;

    while ((ch = fgetc(file))!= EOF) {
        if (index >= maxSize - 1) {
            printf("Error: Buffer overflow.\n");
            exit(1);
        }
        buffer[index++] = ch;
    }
    buffer[index] = '\0';
}

void processSentence(char *sentence, WordCount words[MAX_SENTENCE_SIZE]) {
    char *token;
    int i = 0;

    token = strtok(sentence, ",.?!;:");
    while (token!= NULL) {
        if (i >= MAX_SENTENCE_SIZE) {
            printf("Error: Too many words in sentence.\n");
            exit(1);
        }
        strcpy(words[i].word, token);
        words[i].count = 1;
        i++;
        token = strtok(NULL, ",.?!;:");
    }
}

void printWords(WordCount words[], int size) {
    int i;

    for (i = 0; i < size; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }
}

int main(int argc, char *argv[]) {
    FILE *file;
    char buffer[MAX_SENTENCE_SIZE];
    WordCount words[MAX_SENTENCE_SIZE];
    int sentenceCount = 0;

    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error: Could not open file.\n");
        return 1;
    }

    while (fgets(buffer, MAX_SENTENCE_SIZE, file)!= NULL) {
        processSentence(buffer, words);
        sentenceCount++;
    }

    fclose(file);

    printWords(words, sentenceCount);

    return 0;
}