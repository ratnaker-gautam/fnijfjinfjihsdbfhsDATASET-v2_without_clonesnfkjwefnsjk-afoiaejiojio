//GPT-4o-mini DATASET v1.0 Category: Sentiment analysis tool ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TWEETS 100
#define MAX_LENGTH 280

// Structure to store the sentiment of a tweet
typedef struct {
    char text[MAX_LENGTH];
    int score; // Score: Positive > 0, Negative < 0, Neutral = 0
} Tweet;

// Function to initialize the sentiments map
void initializeSentimentMap(int sentimentMap[]) {
    sentimentMap[0] = 1;  // Positive words
    sentimentMap[1] = -1; // Negative words
}

// Utility function to score a sentence based on simple sentiment mapping
int scoreTweet(const char* tweet, int sentimentMap[]) {
    int score = 0;
    char *word = strtok(tweet, " ");

    while (word != NULL) {
        // Analyze words
        if (strcmp(word, "happy") == 0 || strcmp(word, "love") == 0 || strcmp(word, "great") == 0) {
            score += sentimentMap[0]; // Positive words score
        } 
        else if (strcmp(word, "sad") == 0 || strcmp(word, "hate") == 0 || strcmp(word, "bad") == 0) {
            score += sentimentMap[1]; // Negative words score
        }
        word = strtok(NULL, " "); // Move to the next word
    }
    return score;
}

// Function to analyze and classify tweets
void analyzeTweets(Tweet tweets[], int numTweets) {
    int sentimentMap[2];
    initializeSentimentMap(sentimentMap);

    for (int i = 0; i < numTweets; i++) {
        tweets[i].score = scoreTweet(tweets[i].text, sentimentMap);
    }
}

// Function to print the result of sentiment analysis
void printSentimentResults(const Tweet tweets[], int numTweets) {
    printf("\nSentiment Analysis Results:\n");
    for (int i = 0; i < numTweets; i++) {
        printf("Tweet: %s\n", tweets[i].text);
        if (tweets[i].score > 0) {
            printf("Sentiment: Positive\n");
        } 
        else if (tweets[i].score < 0) {
            printf("Sentiment: Negative\n");
        } 
        else {
            printf("Sentiment: Neutral\n");
        }
        printf("-------\n");
    }
}

// Main function to gather user inputs and perform sentiment analysis
int main() {
    Tweet tweets[MAX_TWEETS];
    int numTweets = 0;

    printf("Welcome to the Sentiment Analysis Tool!\n");
    printf("You can enter up to %d tweets (type 'exit' to finish):\n", MAX_TWEETS);

    while (numTweets < MAX_TWEETS) {
        printf("Enter tweet: ");
        fgets(tweets[numTweets].text, MAX_LENGTH, stdin);
        
        // Remove newline character, if present
        tweets[numTweets].text[strcspn(tweets[numTweets].text, "\n")] = 0;

        if (strcmp(tweets[numTweets].text, "exit") == 0) {
            break; // Exit input loop if 'exit' is entered
        }

        numTweets++;
    }

    // Perform sentiment analysis on the collected tweets
    analyzeTweets(tweets, numTweets);
    
    // Print the analyzed results
    printSentimentResults(tweets, numTweets);

    return 0;
}