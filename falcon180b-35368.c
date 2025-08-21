//Falcon-180B DATASET v1.0 Category: Educational ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000

typedef struct {
    char word[50];
    int count;
} Word;

void read_file(FILE *fp, Word *words) {
    char line[100];
    char *token;
    int i = 0;

    while (fgets(line, 100, fp)!= NULL) {
        token = strtok(line, ",.?!;:\"'");
        while (token!= NULL) {
            if (i >= MAX_WORDS) {
                printf("Error: Maximum number of words exceeded.\n");
                exit(1);
            }
            strcpy(words[i].word, token);
            words[i].count = 1;
            i++;
            token = strtok(NULL, ",.?!;:\"'");
        }
    }
}

void write_file(FILE *fp, Word *words) {
    int i;

    for (i = 0; i < MAX_WORDS; i++) {
        if (words[i].count > 0) {
            fprintf(fp, "%s %d\n", words[i].word, words[i].count);
        }
    }
}

void count_words(Word *words) {
    int i;

    for (i = 0; i < MAX_WORDS; i++) {
        if (words[i].count > 1) {
            printf("%s: %d\n", words[i].word, words[i].count);
        }
    }
}

int main() {
    FILE *fp;
    Word words[MAX_WORDS];

    if ((fp = fopen("input.txt", "r")) == NULL) {
        printf("Error: Unable to open input file.\n");
        exit(1);
    }

    read_file(fp, words);

    if ((fp = fopen("output.txt", "w")) == NULL) {
        printf("Error: Unable to open output file.\n");
        exit(1);
    }

    write_file(fp, words);

    count_words(words);

    fclose(fp);

    return 0;
}