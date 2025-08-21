//GPT-4o-mini DATASET v1.0 Category: Sentiment analysis tool ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <ctype.h>
#include <unistd.h>

#define MAX_INPUT_LENGTH 256
#define POSITIVE_KEYWORDS 6
#define NEGATIVE_KEYWORDS 6

const char *positiveWords[POSITIVE_KEYWORDS] = {
    "good", "happy", "excellent", "great", "amazing", "love"
};

const char *negativeWords[NEGATIVE_KEYWORDS] = {
    "bad", "sad", "horrible", "terrible", "hate", "awful"
};

typedef struct {
    char input[MAX_INPUT_LENGTH];
    int sentimentScore;
} SentimentData;

void *analyzeSentiment(void *arg) {
    SentimentData *data = (SentimentData *)arg;
    data->sentimentScore = 0;

    // Tokenize the input string
    char *token = strtok(data->input, " ");
    while (token != NULL) {
        // Convert to lowercase for case-insensitive comparison
        for (char *p = token; *p; ++p) *p = tolower(*p);

        // Check if the token is a positive word
        for (int i = 0; i < POSITIVE_KEYWORDS; i++) {
            if (strcmp(token, positiveWords[i]) == 0) {
                data->sentimentScore++;
                break;
            }
        }
        
        // Check if the token is a negative word
        for (int i = 0; i < NEGATIVE_KEYWORDS; i++) {
            if (strcmp(token, negativeWords[i]) == 0) {
                data->sentimentScore--;
                break;
            }
        }

        token = strtok(NULL, " ");
    }

    return NULL;
}

void getUserInput(SentimentData *data) {
    printf("Enter a sentence for sentiment analysis: ");
    fgets(data->input, MAX_INPUT_LENGTH, stdin);
    data->input[strcspn(data->input, "\n")] = 0; // Remove newline
}

int main() {
    SentimentData data;
    pthread_t thread;

    while (1) {
        getUserInput(&data);
        
        // Create a thread to analyze sentiment
        if (pthread_create(&thread, NULL, analyzeSentiment, (void *)&data) != 0) {
            perror("Failed to create thread");
            continue;
        }

        // Wait for the analysis thread to finish
        pthread_join(thread, NULL);

        // Print the sentiment score
        if (data.sentimentScore > 0) {
            printf("Sentiment score: Positive (%d)\n", data.sentimentScore);
        } else if (data.sentimentScore < 0) {
            printf("Sentiment score: Negative (%d)\n", data.sentimentScore);
        } else {
            printf("Sentiment score: Neutral (0)\n");
        }

        // Checking for exit condition
        if (strcmp(data.input, "exit") == 0) {
            break;
        }
    }

    return 0;
}