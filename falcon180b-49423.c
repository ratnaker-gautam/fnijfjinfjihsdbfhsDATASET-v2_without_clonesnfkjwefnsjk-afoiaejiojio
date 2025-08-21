//Falcon-180B DATASET v1.0 Category: Text processing ; Style: recursive
#include <stdio.h>
#include <ctype.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LEN 100

typedef struct word_t {
    char str[MAX_WORD_LEN];
    int count;
} word_t;

word_t words[MAX_WORDS];
int num_words = 0;

void add_word(char *str) {
    int i;
    for (i = 0; i < num_words; i++) {
        if (strcmp(str, words[i].str) == 0) {
            words[i].count++;
            return;
        }
    }
    if (num_words >= MAX_WORDS) {
        printf("Error: too many words.\n");
        exit(1);
    }
    strcpy(words[num_words].str, str);
    words[num_words].count = 1;
    num_words++;
}

void print_words() {
    int i;
    for (i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i].str, words[i].count);
    }
}

int main(int argc, char *argv[]) {
    char line[MAX_WORD_LEN];
    char *word;
    int i;
    FILE *fp;

    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error: cannot open file %s.\n", argv[1]);
        exit(1);
    }

    while (fgets(line, MAX_WORD_LEN, fp)!= NULL) {
        word = strtok(line, ",.!?;:");
        while (word!= NULL) {
            add_word(word);
            word = strtok(NULL, ",.!?;:");
        }
    }

    fclose(fp);
    print_words();

    return 0;
}