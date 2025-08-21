//Falcon-180B DATASET v1.0 Category: Spell checking ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORDS 10000
#define MAX_WORD_LEN 20

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} WordCount;

WordCount words[MAX_WORDS];
int numWords = 0;

void addWord(char* word) {
    for (int i = 0; i < numWords; i++) {
        if (strcmp(words[i].word, word) == 0) {
            words[i].count++;
            return;
        }
    }
    if (numWords >= MAX_WORDS) {
        printf("Error: maximum number of words reached\n");
        exit(1);
    }
    strcpy(words[numWords].word, word);
    words[numWords].count = 1;
    numWords++;
}

void printWords(FILE* file) {
    for (int i = 0; i < numWords; i++) {
        fprintf(file, "%s %d\n", words[i].word, words[i].count);
    }
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }
    FILE* file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error: could not open file\n");
        return 1;
    }
    char line[MAX_WORD_LEN];
    while (fgets(line, MAX_WORD_LEN, file)!= NULL) {
        char* word = strtok(line, " \t\n\r\f,.?!;:");
        while (word!= NULL) {
            addWord(word);
            word = strtok(NULL, " \t\n\r\f,.?!;:");
        }
    }
    fclose(file);
    printWords(stdout);
    return 0;
}