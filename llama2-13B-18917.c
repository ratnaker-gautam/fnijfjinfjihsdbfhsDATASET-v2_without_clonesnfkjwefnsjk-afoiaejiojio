//LLAMA2-13B DATASET v1.0 Category: Log analysis ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LOG_LENGTH 1024
#define MAX_WORDS 10

struct log_entry {
    char timestamp[20];
    char word[20];
};

int main() {
    struct log_entry logs[10];
    int i, j;

    // Initialize log array with empty entries
    for (i = 0; i < 10; i++) {
        logs[i].timestamp[0] = '\0';
        logs[i].word[0] = '\0';
    }

    // Read log file
    FILE *log_file = fopen("log.txt", "r");
    if (log_file == NULL) {
        printf("Error: Unable to open log file\n");
        return 1;
    }

    // Read log entries and store in array
    for (i = 0; i < 10; i++) {
        char line[MAX_LOG_LENGTH];
        fgets(line, MAX_LOG_LENGTH, log_file);
        sscanf(line, "%19s %19s", logs[i].timestamp, logs[i].word);
    }

    // Analyze log entries
    for (i = 0; i < 10; i++) {
        for (j = 0; j < 10; j++) {
            if (strcmp(logs[i].word, logs[j].word) == 0) {
                // Found a duplicate word!
                printf("Duplicate word found: %s\n", logs[i].word);
                break;
            }
        }
        if (j == 10) {
            // No duplicates found, print the word and its count
            printf("Unique word: %s\n", logs[i].word);
        }
    }

    // Print the number of unique words
    printf("Total unique words: %d\n", (int)strcspn(logs[0].word, "\0"));

    // Print the most frequent word
    char most_frequent_word[20];
    int most_frequent_count = 0;
    for (i = 0; i < 10; i++) {
        if (strcmp(logs[i].word, most_frequent_word) == 0) {
            most_frequent_count++;
        } else {
            most_frequent_word[0] = '\0';
            most_frequent_count = 1;
        }
    }
    printf("Most frequent word: %s (%d times)\n", most_frequent_word, most_frequent_count);

    // Print the average word length
    int avg_word_length = 0;
    for (i = 0; i < 10; i++) {
        avg_word_length += strcspn(logs[i].word, "\0");
    }
    avg_word_length /= 10;
    printf("Average word length: %d\n", avg_word_length);

    // Print the log entries in reverse order
    for (i = 9; i >= 0; i--) {
        printf("%d: %s\n", i, logs[i].word);
    }

    return 0;
}