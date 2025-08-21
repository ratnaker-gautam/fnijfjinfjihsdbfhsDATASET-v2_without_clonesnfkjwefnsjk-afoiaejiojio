//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define MAX_WORD_LENGTH 32
#define MAX_WORD_COUNT 1000
#define MAX_LOG_SIZE 1000000

typedef struct {
    char word[MAX_WORD_LENGTH + 1];
    int count;
} word_count_t;

void read_log_file(char *filename, char *buffer, int *buffer_size) {
    FILE *fp;
    int bytes_read = 0;

    fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("Error: could not open log file '%s'\n", filename);
        exit(1);
    }

    while ((bytes_read < *buffer_size) && (fgets(buffer + bytes_read, *buffer_size - bytes_read, fp)!= NULL)) {
        bytes_read += strlen(buffer + bytes_read);
    }

    fclose(fp);
}

void process_log_line(char *line, int line_number, word_count_t *word_counts) {
    char *word;
    int word_count = 0;

    word = strtok(line, " ");
    while (word!= NULL) {
        int i;
        for (i = 0; i < strlen(word); i++) {
            word[i] = tolower(word[i]);
        }
        if (strlen(word) > 0) {
            word_counts[word_count].word[0] = word[0];
            strncpy(word_counts[word_count].word + 1, word + 1, MAX_WORD_LENGTH - 1);
            word_counts[word_count].count++;
            word_count++;
        }
        word = strtok(NULL, " ");
    }
}

void print_word_counts(word_count_t *word_counts, int num_words) {
    int i;

    for (i = 0; i < num_words; i++) {
        if (strcmp(word_counts[i].word, "")!= 0) {
            printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
        }
    }
}

int main(int argc, char *argv[]) {
    char log_buffer[MAX_LOG_SIZE];
    int log_buffer_size = MAX_LOG_SIZE;
    int num_words = 0;
    word_count_t word_counts[MAX_WORD_COUNT];

    if (argc!= 2) {
        printf("Usage: %s <log_file>\n", argv[0]);
        exit(1);
    }

    read_log_file(argv[1], log_buffer, &log_buffer_size);

    num_words = 0;
    char *line = log_buffer;
    int line_number = 1;
    while (num_words < MAX_WORD_COUNT && line_number < log_buffer_size) {
        process_log_line(line, line_number, word_counts);
        line += strlen(line) + 1;
        line_number++;
        num_words++;
    }

    print_word_counts(word_counts, num_words);

    return 0;
}