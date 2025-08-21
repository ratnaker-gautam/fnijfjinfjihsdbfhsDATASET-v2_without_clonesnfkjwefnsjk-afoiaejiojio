//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define MAX_WORD_LENGTH 64

// Function to count the number of words in a line of text
int count_words(char* line) {
    int count = 0;
    char* word = strtok(line, " ");
    while (word!= NULL) {
        count++;
        word = strtok(NULL, " ");
    }
    return count;
}

// Function to analyze the frequency of words in a log file
void analyze_log_file(FILE* log_file) {
    char line[MAX_LINE_LENGTH];
    int line_count = 0;
    int word_count = 0;

    // Initialize the word frequency table
    int word_freq[MAX_WORD_LENGTH] = {0};

    // Read the log file line by line
    while (fgets(line, MAX_LINE_LENGTH, log_file)!= NULL) {
        line_count++;

        // Count the number of words in the line
        int word_count_line = count_words(line);
        word_count += word_count_line;

        // Update the word frequency table
        for (int i = 0; i < word_count_line; i++) {
            char* word = strtok(line, " ");
            int word_index = strlen(word) - 1;
            if (word_index >= 0 && word_index < MAX_WORD_LENGTH) {
                word_freq[word_index]++;
            }
        }
    }

    // Print the word frequency table
    printf("Word Frequency:\n");
    for (int i = 0; i < MAX_WORD_LENGTH; i++) {
        if (word_freq[i] > 0) {
            printf("%c : %d\n", i + 'a', word_freq[i]);
        }
    }

    // Print the total number of lines and words in the log file
    printf("\nTotal Lines: %d\n", line_count);
    printf("Total Words: %d\n", word_count);
}

int main() {
    FILE* log_file = fopen("log_file.txt", "r");
    if (log_file == NULL) {
        printf("Error: Unable to open log file.\n");
        return 1;
    }
    analyze_log_file(log_file);
    fclose(log_file);
    return 0;
}