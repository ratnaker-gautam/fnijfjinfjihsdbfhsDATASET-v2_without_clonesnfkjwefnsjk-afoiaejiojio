//Falcon-180B DATASET v1.0 Category: Text processing ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000
#define WORD_LEN 100

typedef struct {
    char word[WORD_LEN];
    int count;
} WordCount;

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error opening file: %s\n", argv[1]);
        return 1;
    }

    char line[1024];
    int line_count = 0;
    WordCount word_counts[MAX_WORDS];
    memset(word_counts, 0, sizeof(word_counts));

    while (fgets(line, sizeof(line), fp)!= NULL) {
        line_count++;
        char *word = strtok(line, ",.?!;:");
        while (word!= NULL) {
            int i;
            for (i = 0; i < MAX_WORDS; i++) {
                if (strcmp(word_counts[i].word, word) == 0) {
                    word_counts[i].count++;
                    break;
                }
            }
            if (i == MAX_WORDS) {
                if (word_counts[MAX_WORDS - 1].count == 0) {
                    strcpy(word_counts[MAX_WORDS - 1].word, word);
                    word_counts[MAX_WORDS - 1].count = 1;
                }
            }
            word = strtok(NULL, ",.?!;:");
        }
    }

    fclose(fp);

    printf("Total lines: %d\n", line_count);
    for (int i = 0; i < MAX_WORDS; i++) {
        if (word_counts[i].count > 0) {
            printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
        }
    }

    return 0;
}