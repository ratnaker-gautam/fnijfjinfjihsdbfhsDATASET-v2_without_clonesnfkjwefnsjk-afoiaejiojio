//Falcon-180B DATASET v1.0 Category: System boot optimizer ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define MAX_WORD_LENGTH 64

typedef struct {
    char *word;
    int count;
} WordCount;

int main() {
    FILE *fp;
    char line[MAX_LINE_LENGTH];
    char word[MAX_WORD_LENGTH];
    WordCount words[256];
    int i, j, k;

    for (i = 0; i < 256; i++) {
        words[i].word = NULL;
        words[i].count = 0;
    }

    fp = fopen("input.txt", "r");
    if (fp == NULL) {
        printf("Error: could not open input file.\n");
        return 1;
    }

    while (fgets(line, MAX_LINE_LENGTH, fp)!= NULL) {
        j = 0;
        for (i = 0; i < strlen(line); i++) {
            if (isalpha(line[i])) {
                word[j++] = tolower(line[i]);
            } else {
                if (j > 0) {
                    word[j] = '\0';
                    k = 0;
                    while (words[k].word!= NULL && strcmp(word, words[k].word)!= 0) {
                        k++;
                    }
                    if (words[k].word == NULL) {
                        words[k].word = strdup(word);
                    }
                    words[k].count++;
                }
                j = 0;
            }
        }
        if (j > 0) {
            word[j] = '\0';
            k = 0;
            while (words[k].word!= NULL && strcmp(word, words[k].word)!= 0) {
                k++;
            }
            if (words[k].word == NULL) {
                words[k].word = strdup(word);
            }
            words[k].count++;
        }
    }

    fclose(fp);

    for (i = 0; i < 256; i++) {
        if (words[i].word!= NULL) {
            printf("%s: %d\n", words[i].word, words[i].count);
        }
    }

    return 0;
}