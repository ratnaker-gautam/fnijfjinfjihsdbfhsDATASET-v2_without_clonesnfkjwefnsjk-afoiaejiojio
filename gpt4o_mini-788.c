//GPT-4o-mini DATASET v1.0 Category: Sentiment analysis tool ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TEXT_LENGTH 1024
#define MAX_WORDS 100
#define POSITIVE_WORDS_FILE "positive-words.txt"
#define NEGATIVE_WORDS_FILE "negative-words.txt"

char *positive_words[MAX_WORDS];
char *negative_words[MAX_WORDS];
int pos_count = 0;
int neg_count = 0;

void load_words(const char *filename, char **words, int *count) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        fprintf(stderr, "Error opening file: %s\n", filename);
        exit(EXIT_FAILURE);
    }
    
    char buffer[MAX_TEXT_LENGTH];
    while (fgets(buffer, sizeof(buffer), file) && *count < MAX_WORDS) {
        buffer[strcspn(buffer, "\n")] = 0; // Remove newline
        words[(*count)++] = strdup(buffer);
    }
    
    fclose(file);
}

int analyze_sentiment(const char *input_text) {
    int positive_score = 0;
    int negative_score = 0;

    char *input_copy = strdup(input_text);
    char *token = strtok(input_copy, " ,.!?;:");
    
    while (token != NULL) {
        for (int i = 0; i < pos_count; i++) {
            if (strcmp(token, positive_words[i]) == 0) {
                positive_score++;
                break;
            }
        }
        for (int j = 0; j < neg_count; j++) {
            if (strcmp(token, negative_words[j]) == 0) {
                negative_score++;
                break;
            }
        }
        token = strtok(NULL, " ,.!?;:");
    }
    
    free(input_copy);
    return positive_score - negative_score;
}

void print_analysis_result(int sentiment_score) {
    if (sentiment_score > 0) {
        printf("The sentiment of the input text is Positive!\n");
    } else if (sentiment_score < 0) {
        printf("The sentiment of the input text is Negative!\n");
    } else {
        printf("The sentiment of the input text is Neutral!\n");
    }
}

void clean_up(char **words, int count) {
    for (int i = 0; i < count; i++) {
        free(words[i]);
    }
}

int main() {
    char input_text[MAX_TEXT_LENGTH];

    // Load positive and negative words
    load_words(POSITIVE_WORDS_FILE, positive_words, &pos_count);
    load_words(NEGATIVE_WORDS_FILE, negative_words, &neg_count);

    // Prompt user for input text
    printf("Enter the text for sentiment analysis (max %d characters):\n", MAX_TEXT_LENGTH);
    fgets(input_text, sizeof(input_text), stdin);
    input_text[strcspn(input_text, "\n")] = 0; // Remove newline
    
    // Analyze sentiment of the input text
    int sentiment_score = analyze_sentiment(input_text);
    
    // Output the result
    print_analysis_result(sentiment_score);
    
    // Clean up dynamically allocated memory
    clean_up(positive_words, pos_count);
    clean_up(negative_words, neg_count);
    
    return 0;
}