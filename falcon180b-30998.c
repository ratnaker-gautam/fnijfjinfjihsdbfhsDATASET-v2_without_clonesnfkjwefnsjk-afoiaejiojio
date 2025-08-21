//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LEN 100
#define MAX_LINE_LEN 1024

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} WordCount;

void init_word_count(WordCount *wc) {
    strcpy(wc->word, "");
    wc->count = 0;
}

void print_word_count(WordCount wc) {
    printf("%s: %d\n", wc.word, wc.count);
}

int main(int argc, char *argv[]) {
    FILE *fp;
    char line[MAX_LINE_LEN];
    WordCount word_count;

    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error opening file %s\n", argv[1]);
        return 1;
    }

    init_word_count(&word_count);

    while (fgets(line, MAX_LINE_LEN, fp)!= NULL) {
        char *p = line;
        char *token = strtok(p, " \t\r\n\f\v");
        while (token!= NULL) {
            if (strlen(token) > MAX_WORD_LEN) {
                printf("Warning: word '%s' is too long and will be truncated.\n", token);
                strncpy(word_count.word, token, MAX_WORD_LEN - 1);
                word_count.word[MAX_WORD_LEN - 1] = '\0';
            } else {
                strcpy(word_count.word, token);
            }
            word_count.count++;
            token = strtok(NULL, " \t\r\n\f\v");
        }
    }

    fclose(fp);

    print_word_count(word_count);

    return 0;
}