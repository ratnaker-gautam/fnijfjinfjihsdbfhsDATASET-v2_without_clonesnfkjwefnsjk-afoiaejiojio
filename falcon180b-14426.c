//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 10000

typedef struct {
    char word[100];
    int count;
} WordCount;

void read_file(FILE *fp, WordCount *wc) {
    char line[1000];
    char *word;
    int len;

    while (fgets(line, sizeof(line), fp)!= NULL) {
        len = strlen(line);
        if (len > 0 && line[len - 1] == '\n') {
            line[--len] = '\0';
        }

        word = strtok(line, " \t\r\n\f\v.,!?;:\"'()[]{}<>");
        while (word!= NULL) {
            if (strlen(word) > 0) {
                int i;
                for (i = 0; i < MAX_WORDS && wc[i].count > 0; i++) {
                    if (strcmp(wc[i].word, word) == 0) {
                        wc[i].count++;
                        break;
                    }
                }
                if (i == MAX_WORDS) {
                    printf("Too many words. Ignoring '%s'.\n", word);
                } else {
                    strcpy(wc[i].word, word);
                    wc[i].count = 1;
                }
            }
            word = strtok(NULL, " \t\r\n\f\v.,!?;:\"'()[]{}<>");
        }
    }
}

void print_word_counts(WordCount *wc) {
    int i;
    for (i = 0; i < MAX_WORDS && wc[i].count > 0; i++) {
        printf("%s: %d\n", wc[i].word, wc[i].count);
    }
}

int main(int argc, char *argv[]) {
    FILE *fp;
    WordCount wc[MAX_WORDS];

    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error opening file '%s'.\n", argv[1]);
        return 1;
    }

    read_file(fp, wc);
    print_word_counts(wc);

    fclose(fp);
    return 0;
}