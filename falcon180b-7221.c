//Falcon-180B DATASET v1.0 Category: Spell checking ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 20

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

WordCount words[MAX_WORDS];
int numWords = 0;

bool loadDictionary(const char* filename) {
    FILE* fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("Error opening dictionary file %s\n", filename);
        return false;
    }

    char line[MAX_WORD_LENGTH];
    while (fgets(line, MAX_WORD_LENGTH, fp)!= NULL) {
        char* word = strtok(line, " \n\r\t");
        while (word!= NULL) {
            int len = strlen(word);
            if (len > MAX_WORD_LENGTH) {
                printf("Ignoring word %s (too long)\n", word);
            } else {
                int i;
                for (i = 0; i < numWords; i++) {
                    if (strcmp(word, words[i].word) == 0) {
                        words[i].count++;
                        break;
                    }
                }
                if (i == numWords) {
                    if (numWords >= MAX_WORDS) {
                        printf("Dictionary full\n");
                        break;
                    }
                    strcpy(words[numWords].word, word);
                    words[numWords].count = 1;
                    numWords++;
                }
            }
            word = strtok(NULL, " \n\r\t");
        }
    }

    fclose(fp);
    return true;
}

bool isWord(const char* word) {
    int len = strlen(word);
    if (len > MAX_WORD_LENGTH) {
        return false;
    }

    int i;
    for (i = 0; i < numWords; i++) {
        if (strcmp(word, words[i].word) == 0) {
            return true;
        }
    }
    return false;
}

void printSuggestions(const char* word) {
    int len = strlen(word);
    if (len <= 2) {
        return;
    }

    int i;
    for (i = 0; i < numWords; i++) {
        if (strncmp(word, words[i].word, len) == 0 && strlen(words[i].word) > len) {
            printf("%s\n", words[i].word);
        }
    }
}

int main(int argc, char** argv) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    if (!loadDictionary(argv[1])) {
        return 1;
    }

    char line[1000];
    while (fgets(line, sizeof(line), stdin)!= NULL) {
        char* word = strtok(line, " \n\r\t,.?!;:");
        while (word!= NULL) {
            if (!isWord(word)) {
                printf("Possible spelling mistake: %s\n", word);
                printSuggestions(word);
            }
            word = strtok(NULL, " \n\r\t,.?!;:");
        }
    }

    return 0;
}