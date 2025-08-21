//Falcon-180B DATASET v1.0 Category: Spell checking ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define MAX_WORD_LEN 20

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} WordCount;

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *fp;
    fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error: Cannot open file %s\n", argv[1]);
        return 1;
    }

    char line[100];
    char *word;
    char *p;
    WordCount words[MAX_WORDS];
    int numWords = 0;
    int i;

    while (fgets(line, sizeof(line), fp)!= NULL) {
        p = line;
        while ((word = strtok(p, ",.!?;:\"'"))!= NULL) {
            p = NULL; // Reset pointer for next token
            if (numWords >= MAX_WORDS) {
                printf("Error: Reached maximum number of words (%d)\n", MAX_WORDS);
                fclose(fp);
                return 1;
            }
            for (i = 0; i < strlen(word); i++) {
                if (!isalpha(word[i])) {
                    word[i] = '\0';
                }
            }
            if (strlen(word) > MAX_WORD_LEN) {
                word[MAX_WORD_LEN - 1] = '\0';
            }
            strcpy(words[numWords].word, word);
            words[numWords].count = 1;
            numWords++;
        }
    }

    fclose(fp);

    printf("Number of unique words: %d\n", numWords);

    for (i = 0; i < numWords; i++) {
        if (words[i].count > 1) {
            printf("%s: %d\n", words[i].word, words[i].count);
        }
    }

    return 0;
}