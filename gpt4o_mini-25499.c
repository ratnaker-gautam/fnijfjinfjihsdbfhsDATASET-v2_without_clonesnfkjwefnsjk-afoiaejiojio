//GPT-4o-mini DATASET v1.0 Category: Sentiment analysis tool ; Style: automated
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_LINES 100
#define MAX_WORDS 50
#define MAX_WORD_LENGTH 20

// Function to read lines from the input file
int read_lines(FILE *file, char lines[MAX_LINES][MAX_WORD_LENGTH]) {
    int count = 0;
    while (count < MAX_LINES && fgets(lines[count], MAX_WORD_LENGTH, file) != NULL) {
        // Remove newline character
        size_t len = strlen(lines[count]);
        if (len > 0 && lines[count][len - 1] == '\n') {
            lines[count][len - 1] = '\0';
        }
        count++;
    }
    return count;
}

// Function to tokenize a line into words
int tokenize(const char *line, char words[MAX_WORDS][MAX_WORD_LENGTH]) {
    int count = 0;
    char *token;
    char *line_copy = strdup(line); // Duplicate line to avoid modifying the original
    token = strtok(line_copy, " ");

    while (token != NULL && count < MAX_WORDS) {
        strncpy(words[count], token, MAX_WORD_LENGTH);
        words[count][MAX_WORD_LENGTH - 1] = '\0'; // Ensure null-termination
        count++;
        token = strtok(NULL, " ");
    }

    free(line_copy); // Free the duplicated line
    return count;
}

// Function to analyze sentiment based on the number of positive and negative words
void analyze_sentiment(const char lines[MAX_LINES][MAX_WORD_LENGTH], int line_count) {
    const char *positive_words[] = {"happy", "joy", "great", "excellent", "wonderful", "good", "fantastic", "love", "like"};
    const char *negative_words[] = {"sad", "bad", "terrible", "horrible", "awful", "hate", "dislike", "angry", "upset"};
    
    int positive_count, negative_count;
    
    for (int i = 0; i < line_count; i++) {
        positive_count = 0;
        negative_count = 0;
        
        char words[MAX_WORDS][MAX_WORD_LENGTH];
        int word_count = tokenize(lines[i], words);
        
        for (int j = 0; j < word_count; j++) {
            for (int k = 0; k < sizeof(positive_words) / sizeof(positive_words[0]); k++) {
                if (strcmp(words[j], positive_words[k]) == 0) {
                    positive_count++;
                }
            }

            for (int k = 0; k < sizeof(negative_words) / sizeof(negative_words[0]); k++) {
                if (strcmp(words[j], negative_words[k]) == 0) {
                    negative_count++;
                }
            }
        }

        printf("Line %d: Positive words: %d, Negative words: %d\n", i + 1, positive_count, negative_count);
        if (positive_count > negative_count) {
            printf("Overall Sentiment: Positive\n\n");
        } else if (negative_count > positive_count) {
            printf("Overall Sentiment: Negative\n\n");
        } else {
            printf("Overall Sentiment: Neutral\n\n");
        }
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <input_file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    FILE *file = fopen(argv[1], "r");
    if (!file) {
        perror("Could not open file");
        return EXIT_FAILURE;
    }

    char lines[MAX_LINES][MAX_WORD_LENGTH];
    int line_count = read_lines(file, lines);
    fclose(file);

    printf("Analyzing sentiment...\n\n");
    analyze_sentiment(lines, line_count);

    return EXIT_SUCCESS;
}