//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_LINE_LENGTH 2048
#define MAX_WORD_LENGTH 32

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

void init_word_count(WordCount *wc) {
    wc->count = 0;
    strcpy(wc->word, "");
}

void add_word(WordCount *wc, char *str) {
    int len = strlen(str);
    if (len > MAX_WORD_LENGTH - 1) {
        len = MAX_WORD_LENGTH - 1;
    }
    strncpy(wc->word, str, len);
    wc->word[len] = '\0';
    wc->count++;
}

void print_word_count(WordCount *wc) {
    printf("%s: %d\n", wc->word, wc->count);
}

void free_word_count(WordCount *wc) {
    wc->count = 0;
    strcpy(wc->word, "");
}

int main(int argc, char *argv[]) {
    if (argc!= 2) {
        printf("Usage: %s <log_file>\n", argv[0]);
        exit(1);
    }

    FILE *fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error: Cannot open file %s\n", argv[1]);
        exit(1);
    }

    char line[MAX_LINE_LENGTH];
    char *word = NULL;
    WordCount wc;
    init_word_count(&wc);

    while (fgets(line, MAX_LINE_LENGTH, fp)!= NULL) {
        word = strtok(line, " ");
        while (word!= NULL) {
            if (isalpha(word[0])) {
                add_word(&wc, word);
            }
            word = strtok(NULL, " ");
        }
    }

    fclose(fp);

    printf("Word count:\n");
    print_word_count(&wc);

    free_word_count(&wc);
    return 0;
}