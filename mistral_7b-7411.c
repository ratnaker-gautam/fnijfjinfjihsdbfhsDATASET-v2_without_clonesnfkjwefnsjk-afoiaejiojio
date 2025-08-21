//MISTRAL-7B DATASET v1.0 Category: Sentiment analysis tool ; Style: funny
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#define MAX_TWEET_LENGTH 140
#define NUM_EMOTIONS 7
#define EMOTION_THRESHOLD 30

typedef struct {
    char name[20];
    int score;
} Emotion;

Emotion emotions[NUM_EMOTIONS] = {
    {"Joy", 10},
    {"Surprise", 5},
    {"Anger", -5},
    {"Sadness", -10},
    {"Fear", -8},
    {"Disgust", -12},
    {"Neutral", 0}
};

int tweet_length(char *tweet) {
    int length = 0;
    while (tweet[length] != '\0') {
        if (tweet[length] == '\n') break;
        length++;
    }
    return length;
}

int analyze_sentiment(char *tweet) {
    int tweet_len = tweet_length(tweet);
    int i, score = 0;

    for (i = 0; i < tweet_len; i++) {
        switch(tweet[i]) {
            case 'A':
            case 'E':
            case 'I':
            case 'O':
            case 'U':
                score += 1;
                break;
            case ' ':
                if (i > 0 && (isalpha(tweet[i-1]) || tweet[i-1] == '\'')) {
                    score += 1;
                }
                break;
            case '!':
            case '.':
            case '?':
                score -= 1;
                break;
            default:
                score += tweet[i] >= 'A' && tweet[i] <= 'Z' ? 1 : 0;
        }
    }

    for (i = 0; i < NUM_EMOTIONS; i++) {
        emotions[i].score += score;
    }

    for (i = 0; i < NUM_EMOTIONS; i++) {
        if (emotions[i].score >= EMOTION_THRESHOLD) {
            return i;
        }
    }

    return -1; // Neutral
}

int main() {
    char tweet[MAX_TWEET_LENGTH];
    int emotion_index;

    printf("Hello there, welcome to MoodSwinger3000!\n");
    printf("Please enter a tweet for analysis (max 140 characters):\n");
    scanf("%s", tweet);

    emotion_index = analyze_sentiment(tweet);

    if (emotion_index >= 0) {
        printf("Your tweet, '%s', is most likely expressing: %s!\n", tweet, emotions[emotion_index].name);
    } else {
        printf("Your tweet, '%s', is as emotional as a wet noodle. Try again!\n", tweet);
    }

    return 0;
}