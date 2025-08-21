//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: creative
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LEN 50

struct Word {
    char word[MAX_WORD_LEN];
    int count;
};

void read_file(FILE *fp, struct Word words[]) {
    char line[MAX_WORD_LEN];
    char *word;
    int i = 0;

    while (fgets(line, MAX_WORD_LEN, fp)!= NULL) {
        word = strtok(line, ",.!?;:");
        while (word!= NULL) {
            if (i >= MAX_WORDS) {
                break;
            }

            if (strlen(word) > MAX_WORD_LEN - 1) {
                word[MAX_WORD_LEN - 1] = '\0';
            }

            strcpy(words[i].word, word);
            words[i].count = 1;

            i++;

            word = strtok(NULL, ",.!?;:");
        }
    }
}

void print_words(struct Word words[], int num_words) {
    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *fp = fopen(argv[1], "r");

    if (fp == NULL) {
        printf("Error: could not open file '%s'\n", argv[1]);
        return 1;
    }

    struct Word words[MAX_WORDS];
    read_file(fp, words);

    fclose(fp);

    print_words(words, MAX_WORDS);

    return 0;
}