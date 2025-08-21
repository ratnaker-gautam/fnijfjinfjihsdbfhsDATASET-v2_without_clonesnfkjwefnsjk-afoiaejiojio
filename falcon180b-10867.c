//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

void readWords(FILE *fp, WordCount *words) {
    char line[MAX_WORD_LENGTH];
    char *word;
    int count = 0;

    while (fgets(line, MAX_WORD_LENGTH, fp)!= NULL) {
        word = strtok(line, ",.?!;:");

        while (word!= NULL) {
            if (strlen(word) > 0) {
                if (count >= MAX_WORDS) {
                    printf("Error: Maximum number of words exceeded.\n");
                    exit(1);
                }

                strcpy(words[count].word, word);
                words[count].count = 1;
                count++;
            }

            word = strtok(NULL, ",.?!;:");
        }
    }
}

void printWordCounts(WordCount *words, int numWords) {
    int i;

    for (i = 0; i < numWords; i++) {
        if (words[i].count > 0) {
            printf("%s: %d\n", words[i].word, words[i].count);
        }
    }
}

int main(int argc, char *argv[]) {
    FILE *fp;
    WordCount words[MAX_WORDS];
    int numWords = 0;

    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    fp = fopen(argv[1], "r");

    if (fp == NULL) {
        printf("Error: Could not open file.\n");
        exit(1);
    }

    readWords(fp, words);
    fclose(fp);

    printWordCounts(words, numWords);

    return 0;
}