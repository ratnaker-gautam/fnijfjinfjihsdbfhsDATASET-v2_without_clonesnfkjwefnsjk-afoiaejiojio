//GPT-4o-mini DATASET v1.0 Category: Sentiment analysis tool ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINES 100     // Maximum number of lines to read
#define MAX_LENGTH 256    // Maximum length of each line
#define POSITIVE_WORDS 3  // Number of positive words
#define NEGATIVE_WORDS 3  // Number of negative words

// Function to read lines from a file
int read_lines(const char *filename, char lines[MAX_LINES][MAX_LENGTH]) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Could not open file");
        return -1;
    }

    int count = 0;
    while (count < MAX_LINES && fgets(lines[count], MAX_LENGTH, file)) {
        lines[count][strcspn(lines[count], "\n")] = '\0'; // Remove newline
        count++;
    }

    fclose(file);
    return count;
}

// Function to analyze sentiment of a line
int analyze_sentiment(const char *line) {
    const char *positive_words[POSITIVE_WORDS] = {"good", "happy", "excellent"};
    const char *negative_words[NEGATIVE_WORDS] = {"bad", "sad", "terrible"};
    
    int sentiment_score = 0;
    
    for (int i = 0; i < POSITIVE_WORDS; i++) {
        if (strstr(line, positive_words[i])) {
            sentiment_score++;
        }
    }

    for (int i = 0; i < NEGATIVE_WORDS; i++) {
        if (strstr(line, negative_words[i])) {
            sentiment_score--;
        }
    }

    return sentiment_score;
}

// Function to print sentiment summary
void print_sentiment_summary(int total_lines, int positive_count, int negative_count, int neutral_count) {
    printf("Sentiment Analysis Summary:\n");
    printf("Total lines analyzed: %d\n", total_lines);
    printf("Positive lines: %d\n", positive_count);
    printf("Negative lines: %d\n", negative_count);
    printf("Neutral lines: %d\n", neutral_count);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    char lines[MAX_LINES][MAX_LENGTH];
    int total_lines = read_lines(argv[1], lines);
    if (total_lines < 0) {
        return EXIT_FAILURE;
    }

    int positive_count = 0;
    int negative_count = 0;
    int neutral_count = 0;

    for (int i = 0; i < total_lines; i++) {
        int sentiment = analyze_sentiment(lines[i]);
        if (sentiment > 0) {
            positive_count++;
        } else if (sentiment < 0) {
            negative_count++;
        } else {
            neutral_count++;
        }
    }

    print_sentiment_summary(total_lines, positive_count, negative_count, neutral_count);

    return EXIT_SUCCESS;
}