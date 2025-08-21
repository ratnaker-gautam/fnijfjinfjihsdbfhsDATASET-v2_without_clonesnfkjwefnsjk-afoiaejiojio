//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LEN 50
#define SPAM_THRESHOLD 0.8

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} WordCount;

void readWords(FILE *fp, WordCount words[]) {
    char line[MAX_WORD_LEN];
    char *word;
    while (fgets(line, MAX_WORD_LEN, fp)!= NULL) {
        word = strtok(line, ",.!?;:");
        while (word!= NULL) {
            if (strlen(word) > 0) {
                int i;
                for (i = 0; i < MAX_WORDS; i++) {
                    if (strcmp(words[i].word, word) == 0) {
                        words[i].count++;
                        break;
                    }
                }
                if (i == MAX_WORDS) {
                    strcpy(words[i].word, word);
                    words[i].count = 1;
                }
            }
            word = strtok(NULL, ",.!?;:");
        }
    }
}

int main() {
    FILE *fp;
    WordCount words[MAX_WORDS];
    int i, spamCount = 0;
    double spamPercentage;

    fp = fopen("love_letter.txt", "r");
    if (fp == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }

    readWords(fp, words);
    fclose(fp);

    for (i = 0; i < MAX_WORDS; i++) {
        if (words[i].count > 0) {
            spamCount += words[i].count;
        }
    }

    spamPercentage = (double)spamCount / (double)(MAX_WORDS - 1) * 100.0;

    if (spamPercentage >= SPAM_THRESHOLD) {
        printf("This love letter contains spam.\n");
    } else {
        printf("This love letter is pure and romantic.\n");
    }

    return 0;
}