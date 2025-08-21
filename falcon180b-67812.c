//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LEN 100
#define MAX_LINE_LEN 1000

// Function prototypes
int is_word(char *str);
int is_punctuation(char c);
int count_words(char *line);
int count_lines(FILE *fp);

int main(int argc, char *argv[]) {
    FILE *fp;
    char line[MAX_LINE_LEN];
    int total_words = 0;

    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error: could not open file %s\n", argv[1]);
        return 1;
    }

    while (fgets(line, MAX_LINE_LEN, fp)!= NULL) {
        total_words += count_words(line);
    }

    printf("Total words: %d\n", total_words);

    fclose(fp);
    return 0;
}

int is_word(char *str) {
    int i;

    for (i = 0; i < strlen(str); i++) {
        if (!isalnum(str[i])) {
            return 0;
        }
    }

    return 1;
}

int is_punctuation(char c) {
    switch (c) {
        case '.':
        case ',':
        case ';':
        case ':':
        case '!':
        case '?':
        case '-':
        case '(':
        case ')':
        case '"':
            return 1;
        default:
            return 0;
    }
}

int count_words(char *line) {
    int i, j, word_count = 0;

    for (i = 0; i < strlen(line); i++) {
        if (is_punctuation(line[i])) {
            continue;
        }

        j = 0;
        while (is_word(&line[i + j])) {
            j++;
        }

        word_count += j;
        i += j - 1;
    }

    return word_count;
}

int count_lines(FILE *fp) {
    char line[MAX_LINE_LEN];
    int line_count = 0;

    while (fgets(line, MAX_LINE_LEN, fp)!= NULL) {
        line_count++;
    }

    return line_count;
}