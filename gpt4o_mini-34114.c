//GPT-4o-mini DATASET v1.0 Category: Sentiment analysis tool ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define POSITIVE_WORDS_FILE "positive-words.txt"
#define NEGATIVE_WORDS_FILE "negative-words.txt"

// Function declarations
void load_words(const char *filename, char words[][MAX_LINE_LENGTH], int *word_count);
int analyze_sentiment(const char *line, char positive_words[][MAX_LINE_LENGTH], int pos_count, 
                      char negative_words[][MAX_LINE_LENGTH], int neg_count);
void to_lower_case(char *str);

int main() {
    char positive_words[100][MAX_LINE_LENGTH];
    char negative_words[100][MAX_LINE_LENGTH];

    int pos_word_count = 0, neg_word_count = 0;

    // Step into the labyrinth of words
    load_words(POSITIVE_WORDS_FILE, positive_words, &pos_word_count);
    load_words(NEGATIVE_WORDS_FILE, negative_words, &neg_word_count);

    char line[MAX_LINE_LENGTH];
    printf("Enter a line for sentiment analysis (type 'exit' to quit):\n");

    while (1) {
        fgets(line, sizeof(line), stdin);
        if (strncmp(line, "exit", 4) == 0) {
            break; // Exit the endless loop
        }

        int sentiment = analyze_sentiment(line, positive_words, pos_word_count, negative_words, neg_word_count);
        if (sentiment > 0) {
            printf("Sentiment: Positive\n");
        } else if (sentiment < 0) {
            printf("Sentiment: Negative\n");
        } else {
            printf("Sentiment: Neutral\n");
        }
    }

    return 0;
}

// Load words from a file into an array
void load_words(const char *filename, char words[][MAX_LINE_LENGTH], int *word_count) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        printf("Could not open file %s for reading.\n", filename);
        exit(EXIT_FAILURE);
    }

    while (fgets(words[*word_count], MAX_LINE_LENGTH, file) && *word_count < 100) {
        to_lower_case(words[*word_count]);
        // Remove newline characters
        words[*word_count][strcspn(words[*word_count], "\n")] = '\0';
        (*word_count)++;
    }
    fclose(file);
}

// Analyze the sentiment of the provided line
int analyze_sentiment(const char *line, char positive_words[][MAX_LINE_LENGTH], int pos_count,
                      char negative_words[][MAX_LINE_LENGTH], int neg_count) {
    int sentiment_score = 0;

    char temp_line[MAX_LINE_LENGTH];
    strcpy(temp_line, line);
    to_lower_case(temp_line);

    // Tokenize the line and analyze each word
    char *token = strtok(temp_line, " \t\r\n");
    while (token != NULL) {
        for (int i = 0; i < pos_count; i++) {
            if (strcmp(token, positive_words[i]) == 0) {
                sentiment_score++;  // Increment for positive word
                break; // No need to check negative words
            }
        }
        for (int j = 0; j < neg_count; j++) {
            if (strcmp(token, negative_words[j]) == 0) {
                sentiment_score--;  // Decrement for negative word
                break; // No need to check positive words
            }
        }
        token = strtok(NULL, " \t\r\n"); // Move to next token
    }

    return sentiment_score;
}

// Convert a string to lower case
void to_lower_case(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}