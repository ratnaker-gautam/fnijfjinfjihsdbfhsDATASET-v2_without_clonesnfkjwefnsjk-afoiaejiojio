//Falcon2-11B DATASET v1.0 Category: Sentiment analysis tool ; Style: thoughtful
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

// Define a struct to hold the sentiment score
struct sentiment {
    float score;
    char sentiment;
};

// Function to calculate the sentiment score based on the sentiment words
float calculateSentimentScore(char *text) {
    int count = 0;
    int score = 0;
    float totalScore = 0;

    // Get the length of the text
    int len = strlen(text);

    // Loop through each word in the text
    for (int i = 0; i < len; i++) {
        // Check if the word is a positive sentiment word
        if (isalnum(text[i]) && isalpha(text[i]) && isupper(text[i]) && strchr("HAPPY JOYFUL EXCITED", tolower(text[i]))!= NULL) {
            score++;
        }

        // Check if the word is a negative sentiment word
        else if (isalnum(text[i]) && isalpha(text[i]) && islower(text[i]) && strchr("SAD SORRY ANGRY", tolower(text[i]))!= NULL) {
            score--;
        }
    }

    // Calculate the average sentiment score
    totalScore = (float)score / (float)(len - 1);

    // Create a struct to hold the sentiment score
    struct sentiment sentiment;
    sentiment.score = totalScore;
    sentiment.sentiment = "positive";

    return sentiment.score;
}

// Function to display the sentiment score
void displaySentimentScore(struct sentiment sentiment) {
    printf("Sentiment Score: %.2f\n", sentiment.score);
    printf("Sentiment: %s\n", sentiment.sentiment);
}

int main() {
    char text[100];
    printf("Enter a text: ");
    fgets(text, sizeof(text), stdin);

    // Calculate the sentiment score
    struct sentiment sentiment = {0, ""};
    sentiment.score = calculateSentimentScore(text);

    // Display the sentiment score
    displaySentimentScore(sentiment);

    return 0;
}