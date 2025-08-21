//Falcon-180B DATASET v1.0 Category: Ebook reader ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LEN 1024
#define MAX_WORD_LEN 64

typedef struct {
    char *word;
    int count;
} WordCount;

int main(int argc, char *argv[]) {
    FILE *fp;
    char line[MAX_LINE_LEN];
    char word[MAX_WORD_LEN];
    WordCount *word_counts = NULL;
    int num_words = 0;
    int i;

    if (argc < 2) {
        printf("Usage: %s <file>\n", argv[0]);
        return 1;
    }

    fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error opening file %s\n", argv[1]);
        return 1;
    }

    while (fgets(line, MAX_LINE_LEN, fp)!= NULL) {
        num_words = 0;
        char *token = strtok(line, " \t\n\r\f\v");
        while (token!= NULL) {
            if (strlen(token) > MAX_WORD_LEN) {
                printf("Error: Word '%s' is too long.\n", token);
                fclose(fp);
                return 1;
            }
            for (i = 0; i < num_words; i++) {
                if (strcmp(word_counts[i].word, token) == 0) {
                    word_counts[i].count++;
                    break;
                }
            }
            if (i == num_words) {
                word_counts = realloc(word_counts, sizeof(WordCount) * (num_words + 1));
                if (word_counts == NULL) {
                    printf("Error: Out of memory.\n");
                    fclose(fp);
                    return 1;
                }
                word_counts[num_words].word = strdup(token);
                word_counts[num_words].count = 1;
                num_words++;
            }
            token = strtok(NULL, " \t\n\r\f\v");
        }
    }

    fclose(fp);

    printf("Word counts:\n");
    for (i = 0; i < num_words; i++) {
        printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
    }

    for (i = 0; i < num_words; i++) {
        free(word_counts[i].word);
    }
    free(word_counts);

    return 0;
}