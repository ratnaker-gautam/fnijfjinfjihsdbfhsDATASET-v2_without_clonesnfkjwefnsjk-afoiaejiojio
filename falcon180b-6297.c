//Falcon-180B DATASET v1.0 Category: Recursive ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LEN 100

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} WordCount;

void readFile(FILE *file, char *filename, WordCount words[], int *numWords) {
    char line[MAX_WORD_LEN];
    char *token;
    int i = 0;

    while (fgets(line, MAX_WORD_LEN, file)!= NULL) {
        token = strtok(line, ",.?!;:");

        while (token!= NULL) {
            if (i >= MAX_WORDS) {
                printf("Error: Too many words in file.\n");
                exit(1);
            }

            strcpy(words[i].word, token);
            words[i].count = 1;
            i++;

            token = strtok(NULL, ",.?!;:");
        }
    }

    *numWords = i;
}

void countWords(char *filename, WordCount words[], int numWords) {
    FILE *file;
    char line[MAX_WORD_LEN];
    char *token;
    int i;

    file = fopen(filename, "r");

    if (file == NULL) {
        printf("Error: File not found.\n");
        exit(1);
    }

    readFile(file, filename, words, &numWords);

    for (i = 0; i < numWords; i++) {
        if (isalpha(words[i].word[0])) {
            printf("%s: %d\n", words[i].word, words[i].count);
        }
    }

    fclose(file);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    WordCount words[MAX_WORDS];
    int numWords = 0;

    countWords(argv[1], words, &numWords);

    return 0;
}