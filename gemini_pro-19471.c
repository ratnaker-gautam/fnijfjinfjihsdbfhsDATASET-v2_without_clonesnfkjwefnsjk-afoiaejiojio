//GEMINI-pro DATASET v1.0 Category: Sentiment analysis tool ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Define a struct to store the sentiment analysis result
typedef struct {
    int positive;
    int negative;
    int neutral;
} SentimentAnalysisResult;

// Define a function to perform sentiment analysis on a given text
SentimentAnalysisResult analyze_sentiment(const char *text) {
    // Initialize the sentiment analysis result
    SentimentAnalysisResult result = {0, 0, 0};

    // Convert the text to lowercase to ignore case sensitivity
    char *lowercase_text = strdup(text);
    for (char *p = lowercase_text; *p != '\0'; p++) {
        *p = tolower(*p);
    }

    // Define a list of positive words
    const char *positive_words[] = {"good", "great", "excellent", "awesome", "superb"};

    // Define a list of negative words
    const char *negative_words[] = {"bad", "terrible", "horrible", "awful", "dreadful"};

    // Iterate over the words in the text
    char *word = strtok(lowercase_text, " ");
    while (word != NULL) {
        // Check if the word is in the list of positive words
        for (int i = 0; i < sizeof(positive_words) / sizeof(char *); i++) {
            if (strcmp(word, positive_words[i]) == 0) {
                result.positive++;
                break;
            }
        }

        // Check if the word is in the list of negative words
        for (int i = 0; i < sizeof(negative_words) / sizeof(char *); i++) {
            if (strcmp(word, negative_words[i]) == 0) {
                result.negative++;
                break;
            }
        }

        // If the word is not in either list, consider it neutral
        if (result.positive == 0 && result.negative == 0) {
            result.neutral++;
        }

        // Get the next word
        word = strtok(NULL, " ");
    }

    // Free the allocated memory
    free(lowercase_text);

    // Return the sentiment analysis result
    return result;
}

// Define a function to print the sentiment analysis result
void print_sentiment_analysis_result(const SentimentAnalysisResult *result) {
    printf("Positive: %d\n", result->positive);
    printf("Negative: %d\n", result->negative);
    printf("Neutral: %d\n", result->neutral);
}

// Define a function to get the sentiment score from the sentiment analysis result
int get_sentiment_score(const SentimentAnalysisResult *result) {
    return result->positive - result->negative;
}

// Define a function to get the sentiment label from the sentiment analysis result
const char *get_sentiment_label(const SentimentAnalysisResult *result) {
    int sentiment_score = get_sentiment_score(result);

    if (sentiment_score > 0) {
        return "Positive";
    } else if (sentiment_score < 0) {
        return "Negative";
    } else {
        return "Neutral";
    }
}

// Define a function to test the sentiment analysis tool
void test_sentiment_analysis_tool() {
    // Define a list of test cases
    const char *test_cases[] = {
        "I love this product!",
        "This product is terrible.",
        "This product is okay.",
        "I'm not sure about this product.",
        "This product is amazing!",
        "This product is the worst.",
        "This product is just okay.",
        "I don't have an opinion about this product.",
        "This product is great!",
        "This product is horrible.",
    };

    // Perform sentiment analysis on each test case
    for (int i = 0; i < sizeof(test_cases) / sizeof(char *); i++) {
        SentimentAnalysisResult result = analyze_sentiment(test_cases[i]);

        // Print the sentiment analysis result
        printf("Test Case: %s\n", test_cases[i]);
        print_sentiment_analysis_result(&result);

        // Get the sentiment score
        int sentiment_score = get_sentiment_score(&result);

        // Get the sentiment label
        const char *sentiment_label = get_sentiment_label(&result);

        // Print the sentiment score and label
        printf("Sentiment Score: %d\n", sentiment_score);
        printf("Sentiment Label: %s\n\n", sentiment_label);
    }
}

// Define the main function
int main() {
    // Test the sentiment analysis tool
    test_sentiment_analysis_tool();

    return 0;
}