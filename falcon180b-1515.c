//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: Romeo and Juliet
#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include <stdlib.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 20

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

void readFile(FILE *file, WordCount words[MAX_WORDS]) {
    char line[1000];
    char word[MAX_WORD_LENGTH];
    int i = 0;

    while (fgets(line, sizeof(line), file)!= NULL) {
        char *p = strtok(line, ",.?!;:\"'");
        while (p!= NULL) {
            int len = strlen(p);
            if (len > MAX_WORD_LENGTH - 1) {
                len = MAX_WORD_LENGTH - 1;
            }
            strncpy(word, p, len);
            word[len] = '\0';

            for (int j = 0; j < i; j++) {
                if (strcmp(words[j].word, word) == 0) {
                    words[j].count++;
                    break;
                }
            }

            if (i < MAX_WORDS - 1) {
                strcpy(words[i].word, word);
                words[i].count = 1;
                i++;
            }

            p = strtok(NULL, ",.?!;:\"'");
        }
    }
}

void printWords(WordCount words[MAX_WORDS], int numWords) {
    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }

    WordCount words[MAX_WORDS];
    readFile(file, words);

    int numWords = 0;
    for (int i = 0; i < MAX_WORDS; i++) {
        if (words[i].count > 0) {
            numWords++;
        }
    }

    printf("Total words: %d\n", numWords);
    printWords(words, numWords);

    fclose(file);
    return 0;
}