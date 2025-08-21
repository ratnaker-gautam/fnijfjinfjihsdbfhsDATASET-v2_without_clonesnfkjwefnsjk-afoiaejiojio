//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} Word;

void read_file(FILE *fp, Word words[]) {
    char line[MAX_WORD_LENGTH];
    int i = 0;
    while (fgets(line, MAX_WORD_LENGTH, fp)!= NULL) {
        int j = 0;
        while (line[j]!= '\0') {
            if (isalpha(line[j])) {
                if (i >= MAX_WORDS) {
                    printf("Error: Too many words!\n");
                    exit(1);
                }
                strcpy(words[i].word, &line[j]);
                words[i].count = 1;
                i++;
            }
            j++;
        }
    }
}

void print_words(Word words[], int num_words) {
    printf("Word\tCount\n");
    for (int i = 0; i < num_words; i++) {
        if (words[i].count > 0) {
            printf("%s\t%d\n", words[i].word, words[i].count);
        }
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Error: No file specified!\n");
        exit(1);
    }
    FILE *fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error: File not found!\n");
        exit(1);
    }
    Word words[MAX_WORDS];
    read_file(fp, words);
    print_words(words, MAX_WORDS);
    fclose(fp);
    return 0;
}