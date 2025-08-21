//GPT-4o-mini DATASET v1.0 Category: Sentiment analysis tool ; Style: thoughtful
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_WORD_LENGTH 50
#define MAX_POS_WORDS 100
#define MAX_NEG_WORDS 100

// Function to remove punctuation from a word
void remove_punctuation(char *word) {
    char *src = word, *dst = word;
    while (*src) {
        if (*src != ',' && *src != '.' && *src != '?' && *src != '!' && *src != ';') {
            *dst++ = *src;
        }
        src++;
    }
    *dst = '\0';
}

// Function to load sentiment words from an array
void load_sentiment_words(char sentiment_words[][MAX_WORD_LENGTH], int *count, const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Failed to open sentiment words file");
        exit(EXIT_FAILURE);
    }

    while (fgets(sentiment_words[*count], MAX_WORD_LENGTH, file)) {
        sentiment_words[*count][strcspn(sentiment_words[*count], "\n")] = 0; // Removing newline
        (*count)++;
    }

    fclose(file);
}

// Function to analyze sentiment
int analyze_sentiment(const char *text, char positive_words[][MAX_WORD_LENGTH], int pos_count,
                     char negative_words[][MAX_WORD_LENGTH], int neg_count) {
    char word[MAX_WORD_LENGTH];
    int sentiment_score = 0;

    const char *delimiter = " ";
    char *text_copy = strdup(text);
    char *token = strtok(text_copy, delimiter);

    while (token != NULL) {
        remove_punctuation(token);
        strcpy(word, token);

        for (int i = 0; i < pos_count; i++) {
            if (strcasecmp(word, positive_words[i]) == 0) {
                sentiment_score++;
                break;
            }
        }

        for (int i = 0; i < neg_count; i++) {
            if (strcasecmp(word, negative_words[i]) == 0) {
                sentiment_score--;
                break;
            }
        }

        token = strtok(NULL, delimiter);
    }

    free(text_copy);
    return sentiment_score;
}

// Main function
int main() {
    char positive_words[MAX_POS_WORDS][MAX_WORD_LENGTH];
    char negative_words[MAX_NEG_WORDS][MAX_WORD_LENGTH];
    int pos_count = 0;
    int neg_count = 0;

    // Load sentiment words from files
    load_sentiment_words(positive_words, &pos_count, "positive-words.txt");
    load_sentiment_words(negative_words, &neg_count, "negative-words.txt");

    char text[1024];
    printf("Enter the text for sentiment analysis:\n");
    fgets(text, sizeof(text), stdin);
    text[strcspn(text, "\n")] = 0; // Remove newline

    int score = analyze_sentiment(text, positive_words, pos_count, negative_words, neg_count);
    
    // Print the sentiment result based on the score
    if (score > 0) {
        printf("The sentiment is Positive!\n");
    } else if (score < 0) {
        printf("The sentiment is Negative.\n");
    } else {
        printf("The sentiment is Neutral.\n");
    }

    return 0;
}