//Falcon-180B DATASET v1.0 Category: Image Classification system ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 100
#define MAX_WORD_LENGTH 20

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

void readFile(FILE *file, char *buffer) {
    int ch;
    int i = 0;

    while ((ch = fgetc(file))!= EOF) {
        if (isalnum(ch)) {
            buffer[i++] = tolower(ch);
        } else if (isspace(ch)) {
            buffer[i] = '\0';
            i = 0;
        }
    }

    buffer[i] = '\0';
}

void countWords(char *buffer, WordCount words[MAX_WORDS]) {
    char *token;
    int i = 0;

    token = strtok(buffer, " \t\n\r\f\v,.?!;:");

    while (token!= NULL && i < MAX_WORDS) {
        strcpy(words[i].word, token);
        words[i].count = 1;
        i++;

        token = strtok(NULL, " \t\n\r\f\v,.?!;:");
    }
}

void printWords(WordCount words[MAX_WORDS], int numWords) {
    int i;

    for (i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }
}

int main() {
    FILE *file;
    char buffer[1024];
    WordCount words[MAX_WORDS];
    int numWords = 0;

    file = fopen("input.txt", "r");

    if (file == NULL) {
        printf("Error opening file\n");
        exit(1);
    }

    while (fgets(buffer, sizeof(buffer), file)!= NULL) {
        countWords(buffer, words);
        numWords += 1;
    }

    fclose(file);

    printWords(words, numWords);

    return 0;
}