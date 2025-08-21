//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define MAX_WORD_LENGTH 64
#define MAX_NUM_WORDS 1000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int compare_words(const void *a, const void *b) {
    const WordCount *wc1 = a;
    const WordCount *wc2 = b;

    return strcmp(wc1->word, wc2->word);
}

int main(int argc, char *argv[]) {
    FILE *fp;
    char line[MAX_LINE_LENGTH];
    char word[MAX_WORD_LENGTH];
    WordCount words[MAX_NUM_WORDS];
    int num_words = 0;
    int i;

    if (argc < 2) {
        printf("Usage: %s <log_file>\n", argv[0]);
        return 1;
    }

    fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error: Could not open file '%s'.\n", argv[1]);
        return 1;
    }

    while (fgets(line, MAX_LINE_LENGTH, fp)!= NULL) {
        char *p = line;
        while (*p!= '\0') {
            if (isspace(*p)) {
                *p = '\0';
            }
            p++;
        }

        num_words = 0;
        words[num_words].word[0] = '\0';
        words[num_words].count = 0;

        p = strtok(line, " ");
        while (p!= NULL) {
            if (num_words >= MAX_NUM_WORDS - 1) {
                printf("Warning: Reached maximum number of words (%d).\n", MAX_NUM_WORDS);
                break;
            }

            strncpy(words[num_words].word, p, MAX_WORD_LENGTH - 1);
            words[num_words].word[MAX_WORD_LENGTH - 1] = '\0';

            for (i = 0; i < num_words; i++) {
                if (strcmp(words[i].word, words[num_words].word) == 0) {
                    words[i].count++;
                    break;
                }
            }

            if (i == num_words) {
                num_words++;
                strcpy(words[num_words - 1].word, p);
                words[num_words - 1].count = 1;
            }

            p = strtok(NULL, " ");
        }

        qsort(words, num_words, sizeof(WordCount), compare_words);

        printf("Line: %s\n", line);
        for (i = 0; i < num_words; i++) {
            printf("Word %d: %s (%d occurrences)\n", i + 1, words[i].word, words[i].count);
        }
        printf("\n");
    }

    fclose(fp);

    return 0;
}