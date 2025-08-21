//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000 // Maximum number of words to count
#define MAX_WORD_LENGTH 100 // Maximum length of a word

struct WordCount {
    char word[MAX_WORD_LENGTH];
    int count;
};

void readFile(FILE *file, struct WordCount words[MAX_WORDS]) {
    char line[MAX_WORD_LENGTH];
    char *token;
    int i = 0;

    while (fgets(line, MAX_WORD_LENGTH, file)!= NULL) {
        token = strtok(line, ",.?!;:\"'");

        while (token!= NULL) {
            if (i >= MAX_WORDS) {
                printf("Too many words! Exiting...\n");
                exit(1);
            }

            strcpy(words[i].word, token);
            words[i].count = 1;
            i++;

            token = strtok(NULL, ",.?!;:\"'");
        }
    }
}

void printWordCounts(struct WordCount words[MAX_WORDS], int numWords) {
    printf("Word\t\tCount\n");
    for (int i = 0; i < numWords; i++) {
        printf("%s\t\t%d\n", words[i].word, words[i].count);
    }
}

int main(int argc, char *argv[]) {
    FILE *file;
    struct WordCount words[MAX_WORDS];
    int numWords = 0;

    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    file = fopen(argv[1], "r");

    if (file == NULL) {
        printf("Error opening file!\n");
        return 1;
    }

    readFile(file, words);
    fclose(file);

    printWordCounts(words, numWords);

    return 0;
}