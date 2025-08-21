//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include <sys/stat.h>

#define MAX_LINE_LENGTH 2048
#define MAX_FIELD_COUNT 100
#define MAX_WORD_LENGTH 50
#define MAX_WORD_COUNT 10000

typedef struct {
    char *key;
    int count;
} word_count_t;

int compare_word_counts(const void *a, const void *b) {
    word_count_t *wc1 = (word_count_t *)a;
    word_count_t *wc2 = (word_count_t *)b;

    if (wc1->count > wc2->count) {
        return -1;
    } else if (wc1->count < wc2->count) {
        return 1;
    } else {
        return 0;
    }
}

int main(int argc, char **argv) {
    FILE *fp;
    char line[MAX_LINE_LENGTH];
    char *word;
    char *delimiters = " \t\r\n\f\v,:;\"'!?@#$%^&*()_+-=[]{}|\\:<>,.?/";
    int line_count = 0;
    int field_count = 0;
    int word_count = 0;
    int max_word_length = 0;
    word_count_t *word_counts = NULL;
    int num_word_counts = 0;

    if (argc < 2) {
        printf("Usage: %s <logfile>\n", argv[0]);
        return 1;
    }

    fp = fopen(argv[1], "r");
    if (fp == NULL) {
        perror(argv[1]);
        return 1;
    }

    while (fgets(line, MAX_LINE_LENGTH, fp)!= NULL) {
        line_count++;
        field_count = 0;
        word = strtok(line, delimiters);
        while (word!= NULL) {
            field_count++;
            if (strlen(word) > max_word_length) {
                max_word_length = strlen(word);
            }
            word_count++;
            word_counts = realloc(word_counts, sizeof(word_count_t) * ++num_word_counts);
            word_counts[num_word_counts - 1].key = strdup(word);
            word_counts[num_word_counts - 1].count = 1;
            word = strtok(NULL, delimiters);
        }
    }

    qsort(word_counts, num_word_counts, sizeof(word_count_t), compare_word_counts);

    printf("Line count: %d\n", line_count);
    printf("Field count: %d\n", field_count);
    printf("Word count: %d\n", word_count);
    printf("Max word length: %d\n", max_word_length);
    printf("Top 10 most frequent words:\n");
    for (int i = 0; i < 10 && i < num_word_counts; i++) {
        printf("%s: %d\n", word_counts[i].key, word_counts[i].count);
    }

    free(word_counts);
    fclose(fp);

    return 0;
}