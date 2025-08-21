//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: Sherlock Holmes
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50
#define DELIMITERS ",.?!;:\"'()[]{}<>"

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

void readFile(FILE* file, char* text) {
    char ch;
    int i = 0;
    while ((ch = fgetc(file))!= EOF) {
        text[i++] = ch;
    }
    text[i] = '\0';
}

void tokenize(char* text, char delimiters[], WordCount words[], int* numWords) {
    char* token = strtok(text, delimiters);
    int j = 0;
    while (token!= NULL && j < MAX_WORDS) {
        strcpy(words[j].word, token);
        words[j].count = 1;
        j++;
        token = strtok(NULL, delimiters);
    }
    *numWords = j;
}

void printWords(WordCount words[], int numWords) {
    printf("Word\tCount\n");
    for (int i = 0; i < numWords; i++) {
        printf("%s\t%d\n", words[i].word, words[i].count);
    }
}

int main() {
    FILE* file;
    char text[100000];
    WordCount words[MAX_WORDS];
    int numWords;

    file = fopen("example.txt", "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    readFile(file, text);
    fclose(file);

    tokenize(text, DELIMITERS, words, &numWords);

    printWords(words, numWords);

    return 0;
}