//Code Llama-13B DATASET v1.0 Category: Sentiment analysis tool ; Style: interoperable
// Sentiment Analysis Tool
#include <stdio.h>
#include <string.h>

#define MAX_LEN 256

// Function to perform sentiment analysis
int sentiment_analysis(char *text) {
    int len = strlen(text);
    int pos = 0, neg = 0;

    // Loop through each character in the text
    for (int i = 0; i < len; i++) {
        // Check for positive words
        if (text[i] == 'h' && text[i+1] == 'a' && text[i+2] == 'p' && text[i+3] == 'p' && text[i+4] == 'y') {
            pos++;
        } else if (text[i] == 'l' && text[i+1] == 'o' && text[i+2] == 'v' && text[i+3] == 'e') {
            pos++;
        }

        // Check for negative words
        if (text[i] == 's' && text[i+1] == 'a' && text[i+2] == 'd') {
            neg++;
        } else if (text[i] == 'a' && text[i+1] == 'n' && text[i+2] == 'g' && text[i+3] == 'r' && text[i+4] == 'y') {
            neg++;
        }
    }

    // Return the sentiment score
    return pos - neg;
}

int main() {
    // Get the input text from the user
    char text[MAX_LEN];
    printf("Enter the text: ");
    fgets(text, MAX_LEN, stdin);

    // Perform sentiment analysis
    int score = sentiment_analysis(text);

    // Print the sentiment score
    if (score > 0) {
        printf("Positive sentiment with score %d\n", score);
    } else if (score < 0) {
        printf("Negative sentiment with score %d\n", score);
    } else {
        printf("Neutral sentiment with score %d\n", score);
    }

    return 0;
}