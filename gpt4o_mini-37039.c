//GPT-4o-mini DATASET v1.0 Category: Sentiment analysis tool ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 256
#define MAX_WORDS 100

// Struct for holding sentiment words
typedef struct {
    char positive[MAX_WORDS][MAX_LINE_LENGTH];
    char negative[MAX_WORDS][MAX_LINE_LENGTH];
    int pos_count;
    int neg_count;
} SentimentDictionary;

// Function to initialize the sentiment dictionary
void init_sentiment_dictionary(SentimentDictionary *dict) {
    dict->pos_count = 0;
    dict->neg_count = 0;
}

// Function to load sentiment words from files
void load_sentiment_words(SentimentDictionary *dict) {
    FILE *pos_file = fopen("positive_words.txt", "r");
    FILE *neg_file = fopen("negative_words.txt", "r");

    if (pos_file == NULL || neg_file == NULL) {
        fprintf(stderr, "Error: Could not open sentiment word files.\n");
        exit(EXIT_FAILURE);
    }

    while (fgets(dict->positive[dict->pos_count], MAX_LINE_LENGTH, pos_file)) {
        // Remove newline character
        dict->positive[dict->pos_count][strcspn(dict->positive[dict->pos_count], "\n")] = 0;
        dict->pos_count++;
    }

    while (fgets(dict->negative[dict->neg_count], MAX_LINE_LENGTH, neg_file)) {
        // Remove newline character
        dict->negative[dict->neg_count][strcspn(dict->negative[dict->neg_count], "\n")] = 0;
        dict->neg_count++;
    }

    fclose(pos_file);
    fclose(neg_file);
}

// Function to analyze sentiment of a given text
int analyze_sentiment(SentimentDictionary *dict, const char *text) {
    int score = 0;
    char *token = strtok(strdup(text), " "); // Tokenize text into words

    while (token != NULL) {
        for (int i = 0; i < dict->pos_count; i++) {
            if (strcasecmp(token, dict->positive[i]) == 0) {
                score++;
            }
        }
        for (int j = 0; j < dict->neg_count; j++) {
            if (strcasecmp(token, dict->negative[j]) == 0) {
                score--;
            }
        }
        token = strtok(NULL, " ");
    }

    return score;
}

// Function to print sentiment score
void print_sentiment_result(int score) {
    printf("Sentiment Score: %d\n", score);
    if (score > 0) {
        printf("Overall Sentiment: Positive\n");
    } else if (score < 0) {
        printf("Overall Sentiment: Negative\n");
    } else {
        printf("Overall Sentiment: Neutral\n");
    }
}

// Main function
int main() {
    SentimentDictionary dict;
    init_sentiment_dictionary(&dict);
    
    load_sentiment_words(&dict);

    char text[MAX_LINE_LENGTH];
    
    printf("Enter a sentence for sentiment analysis:\n");
    if (fgets(text, MAX_LINE_LENGTH, stdin) != NULL) {
        // Remove newline character from input
        text[strcspn(text, "\n")] = 0;

        int sentiment_score = analyze_sentiment(&dict, text);
        print_sentiment_result(sentiment_score);
    }

    return 0;
}