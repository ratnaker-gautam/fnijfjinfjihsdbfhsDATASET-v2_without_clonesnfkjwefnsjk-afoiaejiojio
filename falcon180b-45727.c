//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LEN 32
#define MAX_LINE_LEN 1024

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} WordCount;

int main(int argc, char *argv[]) {
    FILE *fp;
    char line[MAX_LINE_LEN];
    char *word;
    WordCount word_counts[1000];
    int num_words = 0;

    if (argc < 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    fp = fopen(argv[1], "r");
    if (fp == NULL) {
        fprintf(stderr, "Error: could not open file '%s'.\n", argv[1]);
        exit(1);
    }

    while (fgets(line, MAX_LINE_LEN, fp)!= NULL) {
        word = strtok(line, ",.?!;:");
        while (word!= NULL) {
            if (num_words >= 1000) {
                fprintf(stderr, "Error: too many words in file.\n");
                exit(1);
            }
            strcpy(word_counts[num_words].word, word);
            word_counts[num_words].count = 1;
            num_words++;
            word = strtok(NULL, ",.?!;:");
        }
    }

    fclose(fp);

    printf("Word\tCount\n");
    for (int i = 0; i < num_words; i++) {
        printf("%s\t%d\n", word_counts[i].word, word_counts[i].count);
    }

    return 0;
}