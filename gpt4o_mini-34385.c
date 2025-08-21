//GPT-4o-mini DATASET v1.0 Category: Sentiment analysis tool ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_WORDS 1000
#define POSITIVE_WORDS_COUNT 8
#define NEGATIVE_WORDS_COUNT 8

// List of positive and negative words
const char* positive_words[POSITIVE_WORDS_COUNT] = {
    "happy", "joy", "love", "excellent", "great", 
    "fantastic", "wonderful", "amazing"
};

const char* negative_words[NEGATIVE_WORDS_COUNT] = {
    "sad", "terrible", "hate", "awful", "bad", 
    "horrible", "disappointing", "worst"
};

// Function to convert a string to lowercase
void to_lowercase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

// Function to check if a word is in the list of positive words
int is_positive(const char* word) {
    for (int i = 0; i < POSITIVE_WORDS_COUNT; i++) {
        if (strcmp(word, positive_words[i]) == 0) {
            return 1;
        }
    }
    return 0;
}

// Function to check if a word is in the list of negative words
int is_negative(const char* word) {
    for (int i = 0; i < NEGATIVE_WORDS_COUNT; i++) {
        if (strcmp(word, negative_words[i]) == 0) {
            return 1;
        }
    }
    return 0;
}

// Function to perform sentiment analysis on the input text
void analyze_sentiment(const char* text) {
    char words[MAX_WORDS][MAX_WORD_LENGTH];
    int positive_count = 0, negative_count = 0;

    // Tokenize input text into words
    const char* delimiter = " ,.!?;'\n";
    char *text_copy = strdup(text);
    char *token = strtok(text_copy, delimiter);

    while (token != NULL) {
        to_lowercase(token);
        if (is_positive(token)) {
            positive_count++;
        } else if (is_negative(token)) {
            negative_count++;
        }
        strcpy(words[positive_count + negative_count - 1], token);
        token = strtok(NULL, delimiter);
    }

    free(text_copy);

    // Calculate sentiment score
    int sentiment_score = positive_count - negative_count;
    printf("Sentiment Analysis Results:\n");
    printf("Positive Words: %d\n", positive_count);
    printf("Negative Words: %d\n", negative_count);
    printf("Sentiment Score: %d\n", sentiment_score);

    if (sentiment_score > 0) {
        printf("Overall Sentiment: Positive\n");
    } else if (sentiment_score < 0) {
        printf("Overall Sentiment: Negative\n");
    } else {
        printf("Overall Sentiment: Neutral\n");
    }

    printf("Words Analyzed:\n");
    for (int i = 0; i < positive_count + negative_count; i++) {
        printf("%s ", words[i]);
    }
    printf("\n");
}

int main() {
    char input_text[1000];

    printf("Enter text for sentiment analysis:\n");
    fgets(input_text, sizeof(input_text), stdin);

    // Remove newline character if present
    size_t len = strlen(input_text);
    if (len > 0 && input_text[len-1] == '\n') {
        input_text[len-1] = '\0';
    }

    analyze_sentiment(input_text);
    return 0;
}