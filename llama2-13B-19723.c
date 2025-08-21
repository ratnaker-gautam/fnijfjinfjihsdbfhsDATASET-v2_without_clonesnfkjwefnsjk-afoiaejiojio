//LLAMA2-13B DATASET v1.0 Category: Log analysis ; Style: complete
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>

#define MAX_LINE_LEN 1024
#define MAX_WORD_LEN 64

// Function to count the number of words in a given line
int count_words(char *line) {
    int word_count = 0;
    char *token;

    while ((token = strtok(line, " ")) != NULL) {
        word_count++;
    }

    return word_count;
}

// Function to calculate the average word length
double average_word_length(char *line) {
    int word_count = count_words(line);
    int sum = 0;

    if (word_count > 0) {
        for (int i = 0; i < word_count; i++) {
            sum += strlen(line[i]);
        }
        return (double)sum / word_count;
    } else {
        return 0;
    }
}

// Function to calculate the standard deviation of word lengths
double standard_deviation(char *line) {
    int word_count = count_words(line);
    int sum = 0;
    double avg = average_word_length(line);

    if (word_count > 0) {
        for (int i = 0; i < word_count; i++) {
            sum += pow(strlen(line[i]) - avg, 2);
        }
        return sqrt(sum / word_count);
    } else {
        return 0;
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <input_file>\n", argv[0]);
        return 1;
    }

    FILE *input_file = fopen(argv[1], "r");
    if (!input_file) {
        perror("Error opening input file");
        return 2;
    }

    char line[MAX_LINE_LEN];
    int line_count = 0;
    double avg_word_len = 0;
    double std_dev_word_len = 0;

    while (fgets(line, MAX_LINE_LEN, input_file)) {
        line_count++;
        avg_word_len += average_word_length(line);
        std_dev_word_len += standard_deviation(line);
    }

    printf("File contains %d lines\n", line_count);
    printf("Average word length: %f\n", avg_word_len / line_count);
    printf("Standard deviation of word lengths: %f\n", std_dev_word_len / line_count);

    fclose(input_file);

    return 0;
}