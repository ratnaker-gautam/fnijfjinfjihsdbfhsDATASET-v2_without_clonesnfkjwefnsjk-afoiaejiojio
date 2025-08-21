//LLAMA2-13B DATASET v1.0 Category: Log analysis ; Style: minimalist
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define MAX_LINE_LENGTH 1024
#define MAX_LOG_SIZE 1024 * 1024 * 10

int main(void) {
    char *log_file = "example.log";
    FILE *log_fp = fopen(log_file, "r");
    size_t log_size = 0;
    size_t line_count = 0;
    char line[MAX_LINE_LENGTH];

    if (log_fp == NULL) {
        perror("Failed to open log file");
        return 1;
    }

    while (fgets(line, MAX_LINE_LENGTH, log_fp) != NULL) {
        log_size += strlen(line);
        line_count++;
    }

    printf("Log file size: %zu bytes\n", log_size);
    printf("Line count: %zu\n", line_count);

    // Calculate the average line length
    double avg_len = (double) log_size / line_count;
    printf("Average line length: %f\n", avg_len);

    // Calculate the longest line
    char *longest_line = NULL;
    size_t longest_len = 0;
    for (size_t i = 0; i < line_count; i++) {
        size_t len = strlen(line[i]);
        if (len > longest_len) {
            longest_len = len;
            longest_line = line[i];
        }
    }
    printf("Longest line: %s (%zu bytes)\n", longest_line, longest_len);

    // Calculate the most frequent word
    char *most_frequent_word = NULL;
    size_t most_frequent_count = 0;
    for (size_t i = 0; i < line_count; i++) {
        char *word = strtok(line[i], " ");
        while (word != NULL) {
            size_t count = 1;
            for (size_t j = i + 1; j < line_count; j++) {
                if (strcmp(word, strtok(line[j], " ")) == 0) {
                    count++;
                }
            }
            if (count > most_frequent_count) {
                most_frequent_word = word;
                most_frequent_count = count;
            }
            word = strtok(NULL, " ");
        }
    }
    printf("Most frequent word: %s (%zu times)\n", most_frequent_word, most_frequent_count);

    fclose(log_fp);
    return 0;
}