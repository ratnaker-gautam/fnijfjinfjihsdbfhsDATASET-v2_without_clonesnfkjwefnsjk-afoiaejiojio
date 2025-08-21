//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LEN 32

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} WordCount;

void init_word_count(WordCount *wc) {
    wc->count = 0;
    strcpy(wc->word, "");
}

void add_word(WordCount *wc, char *word) {
    strcat(wc->word, word);
    wc->count++;
}

int main(int argc, char **argv) {
    FILE *fp;
    char ch;
    char word[MAX_WORD_LEN];
    WordCount wc;
    int i;

    init_word_count(&wc);

    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error: could not open file %s\n", argv[1]);
        exit(1);
    }

    while ((ch = fgetc(fp))!= EOF) {
        if (isalpha(ch)) {
            strcpy(word, "");
            while (isalpha(ch)) {
                strcat(word, ch);
                ch = fgetc(fp);
            }
            fseek(fp, -1, SEEK_CUR); // back up 1 character
            add_word(&wc, word);
        }
    }

    fclose(fp);

    printf("Word count:\n");
    for (i = 0; i < wc.count; i++) {
        printf("%s: %d\n", wc.word[i], wc.count);
    }

    return 0;
}