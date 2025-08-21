//Falcon-180B DATASET v1.0 Category: Database simulation ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int main() {
    FILE *fp;
    char line[MAX_WORD_LENGTH];
    char delim[] = ",.?!;:\"'";
    WordCount word_counts[MAX_WORDS];
    int num_words = 0;
    int i, j;

    fp = fopen("input.txt", "r");
    if (fp == NULL) {
        printf("Error: Could not open input file.\n");
        exit(1);
    }

    while (fgets(line, MAX_WORD_LENGTH, fp)!= NULL) {
        int len = strlen(line);
        for (i = 0; i < len; i++) {
            if (strchr(delim, line[i])!= NULL) {
                line[i] = '\0';
            }
        }

        for (i = 0; i < num_words; i++) {
            if (strcmp(line, word_counts[i].word) == 0) {
                word_counts[i].count++;
                break;
            }
        }

        if (i == num_words) {
            for (j = 0; j < num_words; j++) {
                if (word_counts[j].count == 0) {
                    strcpy(word_counts[j].word, line);
                    word_counts[j].count = 1;
                    num_words++;
                    break;
                }
            }
        }
    }

    fclose(fp);

    printf("Word\tCount\n");
    for (i = 0; i < num_words; i++) {
        printf("%s\t%d\n", word_counts[i].word, word_counts[i].count);
    }

    return 0;
}