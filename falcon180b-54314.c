//Falcon-180B DATASET v1.0 Category: Ebook reader ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 100
#define MAX_WORD_LENGTH 20

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} word_t;

void load_file(char *filename, word_t *words) {
    FILE *fp;
    char line[MAX_WORD_LENGTH + 1];
    char *word;
    int i = 0;

    fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("Error: could not open file %s\n", filename);
        exit(1);
    }

    while (fgets(line, MAX_WORD_LENGTH + 1, fp)!= NULL) {
        word = strtok(line, ",.?!;:");
        while (word!= NULL) {
            if (i >= MAX_WORDS) {
                printf("Error: too many words in file %s\n", filename);
                exit(1);
            }
            strncpy(words[i].word, word, MAX_WORD_LENGTH);
            words[i].word[MAX_WORD_LENGTH - 1] = '\0';
            words[i].count = 1;
            i++;
            word = strtok(NULL, ",.?!;:");
        }
    }

    fclose(fp);
}

void print_word_counts(word_t *words) {
    int i;

    for (i = 0; i < MAX_WORDS; i++) {
        if (words[i].count > 0) {
            printf("%s: %d\n", words[i].word, words[i].count);
        }
    }
}

int main(int argc, char *argv[]) {
    word_t words[MAX_WORDS];
    int i;

    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    load_file(argv[1], words);
    print_word_counts(words);

    return 0;
}