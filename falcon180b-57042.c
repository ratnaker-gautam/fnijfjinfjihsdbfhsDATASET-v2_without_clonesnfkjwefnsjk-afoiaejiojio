//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORD_LEN 1024
#define MAX_LINE_LEN 8192

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} WordCount;

int main(int argc, char *argv[]) {
    FILE *fp;
    char line[MAX_LINE_LEN];
    char *word;
    WordCount wc[100000];
    int num_words = 0;
    int i, j;

    if (argc < 2) {
        printf("Usage: %s filename\n", argv[0]);
        exit(1);
    }

    fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error: cannot open file %s\n", argv[1]);
        exit(1);
    }

    while (fgets(line, MAX_LINE_LEN, fp)!= NULL) {
        num_words = 0;
        word = strtok(line, ",.?!;:");
        while (word!= NULL) {
            for (i = 0; i < strlen(word); i++) {
                if (!isalpha(word[i])) {
                    word[i] = '\0';
                }
            }
            for (j = 0; j < num_words; j++) {
                if (strcmp(wc[j].word, word) == 0) {
                    wc[j].count++;
                    break;
                }
            }
            if (j == num_words) {
                strcpy(wc[num_words].word, word);
                wc[num_words].count = 1;
                num_words++;
            }
            word = strtok(NULL, ",.?!;:");
        }
    }

    for (i = 0; i < num_words; i++) {
        printf("%s: %d\n", wc[i].word, wc[i].count);
    }

    fclose(fp);
    return 0;
}