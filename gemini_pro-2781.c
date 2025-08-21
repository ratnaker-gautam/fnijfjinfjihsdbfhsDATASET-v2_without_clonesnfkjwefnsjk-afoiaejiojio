//GEMINI-pro DATASET v1.0 Category: Sentiment analysis tool ; Style: synchronous
#include <stdio.h>
#include <string.h>

int main() {
    // Define the sentiment analysis function
    int sentiment_analysis(char *text) {
        // Create a dictionary of positive and negative words
        char *positive_words[] = {"good", "great", "excellent", "awesome", "superb"};
        char *negative_words[] = {"bad", "terrible", "awful", "horrible", "dreadful"};

        // Initialize the sentiment score
        int sentiment_score = 0;

        // Tokenize the text
        char *tokens[100];
        int num_tokens = 0;
        char *token = strtok(text, " ");
        while (token != NULL) {
            tokens[num_tokens++] = token;
            token = strtok(NULL, " ");
        }

        // Iterate over the tokens and update the sentiment score
        for (int i = 0; i < num_tokens; i++) {
            for (int j = 0; j < sizeof(positive_words) / sizeof(char *); j++) {
                if (strcmp(tokens[i], positive_words[j]) == 0) {
                    sentiment_score++;
                    break;
                }
            }
            for (int j = 0; j < sizeof(negative_words) / sizeof(char *); j++) {
                if (strcmp(tokens[i], negative_words[j]) == 0) {
                    sentiment_score--;
                    break;
                }
            }
        }

        // Return the sentiment score
        return sentiment_score;
    }

    // Get the text from the user
    char text[1000];
    printf("Enter the text: ");
    gets(text);

    // Perform sentiment analysis on the text
    int sentiment_score = sentiment_analysis(text);

    // Print the sentiment score
    printf("The sentiment score is: %d\n", sentiment_score);

    return 0;
}