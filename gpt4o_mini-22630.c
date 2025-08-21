//GPT-4o-mini DATASET v1.0 Category: Sentiment analysis tool ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORD_LENGTH 100
#define MAX_TWEETS 1000
#define MAX_EMOTIONS 10

typedef struct {
    char word[MAX_WORD_LENGTH];
    int sentiment;
} EmotionWord;

typedef struct {
    EmotionWord emotions[MAX_EMOTIONS];
    int count;
} EmotionList;

typedef struct {
    char tweet[MAX_WORD_LENGTH];
    int sentimentScore; // -1 for negative, 0 for neutral, 1 for positive
} Tweet;

void loadEmotionWords(EmotionList *emotionList) {
    // Initializing predefined emotional words and their corresponding scores
    strcpy(emotionList->emotions[0].word, "happy");
    emotionList->emotions[0].sentiment = 1;

    strcpy(emotionList->emotions[1].word, "joy");
    emotionList->emotions[1].sentiment = 1;

    strcpy(emotionList->emotions[2].word, "love");
    emotionList->emotions[2].sentiment = 1;

    strcpy(emotionList->emotions[3].word, "great");
    emotionList->emotions[3].sentiment = 1;

    strcpy(emotionList->emotions[4].word, "sad");
    emotionList->emotions[4].sentiment = -1;

    strcpy(emotionList->emotions[5].word, "hate");
    emotionList->emotions[5].sentiment = -1;

    strcpy(emotionList->emotions[6].word, "bad");
    emotionList->emotions[6].sentiment = -1;

    strcpy(emotionList->emotions[7].word, "angry");
    emotionList->emotions[7].sentiment = -1;

    emotionList->count = 8; // Total number of emotion words
}

int analyzeSentiment(char *tweet, EmotionList *emotionList) {
    int score = 0;
    char *token = strtok(tweet, " "); // Tokenize the tweet by spaces.

    while (token != NULL) {
        for (int i = 0; i < emotionList->count; i++) {
            if (strcmp(token, emotionList->emotions[i].word) == 0) {
                score += emotionList->emotions[i].sentiment;
            }
        }
        token = strtok(NULL, " "); // Continue tokenization
    }

    // Normalize score to fit -1, 0, 1
    if (score > 0) return 1;
    if (score < 0) return -1;
    return 0; // neutral
}

void readTweets(Tweet *tweets, int *tweetCount) {
    printf("Enter the number of tweets: ");
    scanf("%d", tweetCount);
    getchar(); // consume newline

    for (int i = 0; i < *tweetCount; i++) {
        printf("Enter tweet %d: ", i + 1);
        fgets(tweets[i].tweet, MAX_WORD_LENGTH, stdin);
        tweets[i].tweet[strcspn(tweets[i].tweet, "\n")] = 0; // Remove trailing newline
    }
}

void printSentimentResults(Tweet *tweets, int tweetCount) {
    printf("\nSentiment Analysis Results:\n");
    for (int i = 0; i < tweetCount; i++) {
        printf("Tweet: \"%s\" - Sentiment: ", tweets[i].tweet);
        if (tweets[i].sentimentScore > 0) {
            printf("Positive\n");
        } else if (tweets[i].sentimentScore < 0) {
            printf("Negative\n");
        } else {
            printf("Neutral\n");
        }
    }
}

int main() {
    EmotionList emotionList;
    loadEmotionWords(&emotionList);

    Tweet tweets[MAX_TWEETS];
    int tweetCount;
    readTweets(tweets, &tweetCount);

    for (int i = 0; i < tweetCount; i++) {
        tweets[i].sentimentScore = analyzeSentiment(tweets[i].tweet, &emotionList);
    }

    printSentimentResults(tweets, tweetCount);
    return 0;
}