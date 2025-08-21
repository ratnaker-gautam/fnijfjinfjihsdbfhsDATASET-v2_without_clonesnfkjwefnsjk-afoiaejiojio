//Falcon-180B DATASET v1.0 Category: Cat Language Translator ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

void read_file(FILE *fp, char *filename) {
    char line[MAX_LINE_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, fp)!= NULL) {
        char *p = line;
        while (*p!= '\n' && *p!= '\0') {
            if (isalpha(*p)) {
                int i = 0;
                while (isalpha(*p) && i < MAX_WORD_LENGTH - 1) {
                    strncat(line, p, 1);
                    p++;
                    i++;
                }
                strncat(line, " ", 1);
            } else {
                p++;
            }
        }
        strcat(line, "\n");
        printf("%s", line);
    }
}

void count_words(char *filename) {
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("Error: could not open file %s\n", filename);
        exit(1);
    }
    WordCount words[MAX_LINE_LENGTH];
    int num_words = 0;
    read_file(fp, filename);
    for (int i = 0; i < num_words; i++) {
        for (int j = 0; j < num_words; j++) {
            if (strcmp(words[i].word, words[j].word) == 0) {
                words[i].count += words[j].count;
                words[j].count = 0;
            }
        }
    }
    printf("Word count:\n");
    for (int i = 0; i < num_words; i++) {
        if (words[i].count > 0) {
            printf("%s: %d\n", words[i].word, words[i].count);
        }
    }
    fclose(fp);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }
    count_words(argv[1]);
    return 0;
}