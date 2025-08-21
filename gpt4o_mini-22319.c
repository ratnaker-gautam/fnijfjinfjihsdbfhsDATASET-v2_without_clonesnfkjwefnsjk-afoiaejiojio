//GPT-4o-mini DATASET v1.0 Category: Sentiment analysis tool ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

#define MAX_WORDS 100
#define MAX_LENGTH 100
#define POSITIVE_WORDS_FILE "positive-words.txt"
#define NEGATIVE_WORDS_FILE "negative-words.txt"

// Function prototypes
int analyze_sentiment(char *text);
void load_words(const char *filename, char words[MAX_WORDS][MAX_LENGTH], int *count);
int count_sentiment(char *text, char words[MAX_WORDS][MAX_LENGTH], int word_count);
void exec_analysis(char *text);

int main() {
    char input_text[1000];
    printf("Enter the text for sentiment analysis:\n");
    fgets(input_text, sizeof(input_text), stdin);

    // Create a process for analysis
    pid_t pid = fork();
    if (pid < 0) {
        fprintf(stderr, "Fork failed\n");
        return 1;
    } else if (pid == 0) { 
        // Child process executes the sentiment analysis
        exec_analysis(input_text);
        exit(0);
    } else { 
        // Parent process waits for child execution
        wait(NULL);
        printf("Sentiment analysis complete.\n");
    }

    return 0;
}

// Function to execute the sentiment analysis
void exec_analysis(char *text) {
    char positive_words[MAX_WORDS][MAX_LENGTH];
    char negative_words[MAX_WORDS][MAX_LENGTH];

    int positive_count = 0;
    int negative_count = 0;

    // Load sentiment words
    load_words(POSITIVE_WORDS_FILE, positive_words, &positive_count);
    load_words(NEGATIVE_WORDS_FILE, negative_words, &negative_count);
    
    // Analyze sentiment
    int pos_score = count_sentiment(text, positive_words, positive_count);
    int neg_score = count_sentiment(text, negative_words, negative_count);

    // Print results
    printf("Positive Sentiment Score: %d\n", pos_score);
    printf("Negative Sentiment Score: %d\n", neg_score);
    if (pos_score > neg_score) {
        printf("Overall Sentiment: Positive\n");
    } else if (neg_score > pos_score) {
        printf("Overall Sentiment: Negative\n");
    } else {
        printf("Overall Sentiment: Neutral\n");
    }
}

// Load sentiment words from a file
void load_words(const char *filename, char words[MAX_WORDS][MAX_LENGTH], int *count) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        fprintf(stderr, "Could not open file: %s\n", filename);
        exit(1);
    }

    while (fgets(words[*count], MAX_LENGTH, file) != NULL && *count < MAX_WORDS) {
        // Remove newline character from the end, if present
        words[*count][strcspn(words[*count], "\n")] = 0;
        (*count)++;
    }
    fclose(file);
}

// Count sentiment score based on a list of words
int count_sentiment(char *text, char words[MAX_WORDS][MAX_LENGTH], int word_count) {
    char *token;
    int score = 0;

    // Tokenize the input text
    token = strtok(text, " ,.!?;:\n");
    while (token != NULL) {
        for (int i = 0; i < word_count; i++) {
            if (strcasecmp(token, words[i]) == 0) {
                score++;
                break;
            }
        }
        token = strtok(NULL, " ,.!?;:\n");
    }
    return score;
}