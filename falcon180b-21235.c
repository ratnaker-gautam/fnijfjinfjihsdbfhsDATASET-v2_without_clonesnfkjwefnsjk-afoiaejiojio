//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LOG_SIZE 1000000
#define MAX_WORD_LENGTH 50

struct word_count {
    char word[MAX_WORD_LENGTH];
    int count;
};

int compare_word_counts(const void* a, const void* b) {
    const struct word_count* wc1 = a;
    const struct word_count* wc2 = b;
    return wc2->count - wc1->count;
}

int main() {
    FILE* log_file = fopen("logfile.txt", "r");
    if (log_file == NULL) {
        printf("Error: Could not open log file.\n");
        exit(1);
    }

    char log_buffer[MAX_LOG_SIZE];
    char* log_data = fgets(log_buffer, MAX_LOG_SIZE, log_file);
    fclose(log_file);

    int log_size = strlen(log_data);
    char* word_start = log_data;
    char* word_end;
    struct word_count word_counts[1000];
    int num_word_counts = 0;

    while (num_word_counts < 1000 && (word_end = strpbrk(word_start, " \n\r\t\f\v"))!= NULL) {
        int word_length = word_end - word_start;
        if (word_length > 0 && word_length < MAX_WORD_LENGTH) {
            strncpy(word_counts[num_word_counts].word, word_start, word_length);
            word_counts[num_word_counts].word[word_length] = '\0';
            word_counts[num_word_counts++].count = 1;
        }
        word_start = word_end + 1;
    }

    qsort(word_counts, num_word_counts, sizeof(struct word_count), compare_word_counts);

    printf("Top 10 most frequent words:\n");
    for (int i = 0; i < num_word_counts && i < 10; i++) {
        printf("%d. %s: %d\n", i + 1, word_counts[i].word, word_counts[i].count);
    }

    return 0;
}