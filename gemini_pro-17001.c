//GEMINI-pro DATASET v1.0 Category: Sentiment analysis tool ; Style: post-apocalyptic
#include <stdio.h>
#include <string.h>

#define MAX_SENTIMENT_SCORE 10
#define MIN_SENTIMENT_SCORE -10

int main() {
    // Initialize the sentiment analysis tool.
    char *positive_words[] = {"good", "great", "awesome", "superb", "fantastic"};
    char *negative_words[] = {"bad", "terrible", "awful", "horrible", "dreadful"};
    int positive_word_count = sizeof(positive_words) / sizeof(char *);
    int negative_word_count = sizeof(negative_words) / sizeof(char *);

    // Get the input text from the user.
    char input_text[1024];
    printf("Enter your text: ");
    fgets(input_text, sizeof(input_text), stdin);

    // Tokenize the input text.
    char *tokens[1024];
    int token_count = 0;
    char *token = strtok(input_text, " ");
    while (token != NULL) {
        tokens[token_count] = token;
        token_count++;
        token = strtok(NULL, " ");
    }

    // Calculate the sentiment score.
    int sentiment_score = 0;
    for (int i = 0; i < token_count; i++) {
        for (int j = 0; j < positive_word_count; j++) {
            if (strcmp(tokens[i], positive_words[j]) == 0) {
                sentiment_score++;
            }
        }
        for (int k = 0; k < negative_word_count; k++) {
            if (strcmp(tokens[i], negative_words[k]) == 0) {
                sentiment_score--;
            }
        }
    }

    // Print the sentiment score.
    printf("Sentiment score: %d\n", sentiment_score);

    // Interpret the sentiment score.
    if (sentiment_score > 0) {
        printf("The text is positive.\n");
    } else if (sentiment_score < 0) {
        printf("The text is negative.\n");
    } else {
        printf("The text is neutral.\n");
    }

    return 0;
}