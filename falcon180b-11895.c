//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 4096
#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 64

struct word_count {
    char word[MAX_WORD_LENGTH];
    int count;
};

int main(int argc, char *argv[]) {
    FILE *fp;
    char line[MAX_LINE_LENGTH];
    char word[MAX_WORD_LENGTH];
    struct word_count words[MAX_WORDS];
    int num_words = 0;
    int i;

    if (argc < 2) {
        fprintf(stderr, "Usage: %s <logfile>\n", argv[0]);
        exit(1);
    }

    fp = fopen(argv[1], "r");
    if (fp == NULL) {
        fprintf(stderr, "Error opening %s\n", argv[1]);
        exit(1);
    }

    while (fgets(line, MAX_LINE_LENGTH, fp)!= NULL) {
        char *p = strtok(line, " \t\r\n");
        while (p!= NULL) {
            if (num_words >= MAX_WORDS) {
                fprintf(stderr, "Too many words in line\n");
                exit(1);
            }
            strncpy(words[num_words].word, p, MAX_WORD_LENGTH - 1);
            words[num_words].word[MAX_WORD_LENGTH - 1] = '\0';
            words[num_words].count = 1;
            num_words++;
            p = strtok(NULL, " \t\r\n");
        }
    }

    fclose(fp);

    for (i = 0; i < num_words; i++) {
        printf("%s %d\n", words[i].word, words[i].count);
    }

    return 0;
}