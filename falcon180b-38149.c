//Falcon-180B DATASET v1.0 Category: Educational ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 100

typedef struct {
    char *word;
    int count;
} WordCount;

void read_file(FILE *fp, char *filename) {
    char ch;
    int in_word = 0;
    char word[MAX_WORD_LENGTH];
    memset(word, 0, sizeof(word));
    while ((ch = fgetc(fp))!= EOF) {
        if (isalpha(ch)) {
            if (!in_word) {
                in_word = 1;
            }
            strncat(word, &ch, 1);
        } else if (in_word) {
            in_word = 0;
            strcat(word, " ");
        }
    }
    if (in_word) {
        strcat(word, " ");
    }
    printf("%s\n", word);
}

void count_words(char *filename) {
    FILE *fp;
    fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("Cannot open file %s\n", filename);
        exit(1);
    }
    read_file(fp, filename);
    fclose(fp);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s filename\n", argv[0]);
        exit(1);
    }
    count_words(argv[1]);
    return 0;
}