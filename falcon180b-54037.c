//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: sophisticated
#include <stdio.h>
#include <ctype.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORD_LEN 1024
#define MAX_LINE_LEN 4096

int main(int argc, char *argv[]) {
    char line[MAX_LINE_LEN];
    char word[MAX_WORD_LEN];
    int word_count = 0;
    int letter_count = 0;
    int line_count = 0;
    int word_length;
    char *p;

    FILE *fp;

    if (argc < 2) {
        printf("Please provide a file name as an argument.\n");
        return 1;
    }

    fp = fopen(argv[1], "r");

    if (fp == NULL) {
        printf("Error: Could not open file '%s'.\n", argv[1]);
        return 1;
    }

    while (fgets(line, MAX_LINE_LEN, fp)!= NULL) {
        line_count++;

        p = strtok(line, ",.?!;:");
        while (p!= NULL) {
            word_count++;

            word_length = strlen(p);

            if (word_length > MAX_WORD_LEN) {
                printf("Warning: Word '%s' is too long and will be truncated.\n", p);
                word_length = MAX_WORD_LEN;
            }

            strncpy(word, p, MAX_WORD_LEN);
            word[word_length] = '\0';

            letter_count += strlen(word);

            p = strtok(NULL, ",.?!;:");
        }
    }

    printf("Total lines: %d\n", line_count);
    printf("Total words: %d\n", word_count);
    printf("Total letters: %d\n", letter_count);

    fclose(fp);

    return 0;
}