//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_LOG_LINES 1000
#define MAX_WORD_LEN 50

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} WordCount;

int compare_words(const void *a, const void *b) {
    WordCount *wc1 = (WordCount *)a;
    WordCount *wc2 = (WordCount *)b;

    return strcmp(wc1->word, wc2->word);
}

int main() {
    FILE *log_file;
    char log_line[MAX_LOG_LINES];
    char word[MAX_WORD_LEN];
    WordCount word_counts[MAX_WORD_LEN];
    int num_words = 0;

    log_file = fopen("logfile.txt", "r");

    if (log_file == NULL) {
        printf("Error: Could not open log file.\n");
        exit(1);
    }

    while (fgets(log_line, MAX_LOG_LINES, log_file)!= NULL) {
        char *token = strtok(log_line, " ");

        while (token!= NULL) {
            if (num_words >= MAX_WORD_LEN) {
                printf("Error: Too many words in log file.\n");
                exit(1);
            }

            strcpy(word_counts[num_words].word, token);
            word_counts[num_words].count = 1;

            num_words++;

            token = strtok(NULL, " ");
        }
    }

    fclose(log_file);

    qsort(word_counts, num_words, sizeof(WordCount), compare_words);

    printf("Word count:\n");

    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
    }

    return 0;
}