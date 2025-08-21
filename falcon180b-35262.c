//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LOG_SIZE 50000
#define MAX_WORDS_PER_LINE 10

struct word_count {
    char word[50];
    int count;
};

int compare_words(const void *a, const void *b) {
    struct word_count *word1 = (struct word_count *)a;
    struct word_count *word2 = (struct word_count *)b;
    return strcmp(word1->word, word2->word);
}

void print_word_counts(struct word_count *word_counts, int num_words) {
    qsort(word_counts, num_words, sizeof(struct word_count), compare_words);
    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
    }
}

int main() {
    FILE *log_file;
    char log_line[MAX_LOG_SIZE];
    char *token;
    struct word_count word_counts[MAX_WORDS_PER_LINE];
    int num_words = 0;

    log_file = fopen("logfile.txt", "r");
    if (log_file == NULL) {
        printf("Error: could not open log file.\n");
        exit(1);
    }

    while (fgets(log_line, MAX_LOG_SIZE, log_file)!= NULL) {
        token = strtok(log_line, " ");
        while (token!= NULL) {
            if (num_words >= MAX_WORDS_PER_LINE) {
                printf("Warning: maximum number of words per line reached.\n");
                break;
            }
            strcpy(word_counts[num_words].word, token);
            word_counts[num_words].count = 1;
            num_words++;
            token = strtok(NULL, " ");
        }
    }

    fclose(log_file);
    print_word_counts(word_counts, num_words);

    return 0;
}