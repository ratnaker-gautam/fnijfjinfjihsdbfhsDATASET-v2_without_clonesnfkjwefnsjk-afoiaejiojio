//GPT-4o-mini DATASET v1.0 Category: Sentiment analysis tool ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>

#define MAX_SENTENCES 100
#define MAX_LENGTH 256

const char *positive_words[] = {"happy", "good", "great", "wonderful", "excellent", "love", "amazing", "awesome"};
const char *negative_words[] = {"sad", "bad", "terrible", "horrible", "awful", "hate", "disgusting", "worst"};
const int POSITIVE_WORD_COUNT = 8;
const int NEGATIVE_WORD_COUNT = 8;

typedef struct {
    char sentence[MAX_LENGTH];
    int sentiment; // 1 for positive, -1 for negative, 0 for neutral
} SentenceData;

void *analyze_sentiment(void *arg) {
    SentenceData *data = (SentenceData *)arg;
    int positive_count = 0, negative_count = 0;

    // Convert sentence to lowercase for analysis
    char sentence_lower[MAX_LENGTH];
    for (int i = 0; data->sentence[i]; i++) {
        sentence_lower[i] = tolower(data->sentence[i]);
    }
    sentence_lower[strlen(data->sentence)] = '\0';

    // Analyze for positive words
    for (int i = 0; i < POSITIVE_WORD_COUNT; i++) {
        if (strstr(sentence_lower, positive_words[i]) != NULL) {
            positive_count++;
        }
    }

    // Analyze for negative words
    for (int i = 0; i < NEGATIVE_WORD_COUNT; i++) {
        if (strstr(sentence_lower, negative_words[i]) != NULL) {
            negative_count++;
        }
    }

    // Determine sentiment
    if (positive_count > negative_count) {
        data->sentiment = 1;
    } else if (negative_count > positive_count) {
        data->sentiment = -1;
    } else {
        data->sentiment = 0;
    }

    pthread_exit(NULL);
}

int main() {
    pthread_t threads[MAX_SENTENCES];
    SentenceData sentences[MAX_SENTENCES];
    int count = 0;

    printf("Enter sentences (type 'exit' to finish):\n");

    while (1) {
        if (count >= MAX_SENTENCES) {
            printf("Maximum number of sentences reached.\n");
            break;
        }
        printf("Sentence %d: ", count + 1);
        fgets(sentences[count].sentence, MAX_LENGTH, stdin);

        // Remove newline character from fgets
        size_t len = strlen(sentences[count].sentence);
        if (len > 0 && sentences[count].sentence[len - 1] == '\n') {
            sentences[count].sentence[len - 1] = '\0';
        }

        if (strcmp(sentences[count].sentence, "exit") == 0) {
            break;
        }
        
        // Create a thread for each sentence
        if (pthread_create(&threads[count], NULL, analyze_sentiment, (void *)&sentences[count]) != 0) {
            fprintf(stderr, "Error creating thread for sentence %d\n", count + 1);
            return 1;
        }
        count++;
    }

    // Wait for all threads to finish
    for (int i = 0; i < count; i++) {
        pthread_join(threads[i], NULL);
    }

    // Print results
    printf("\nSentiment Analysis Results:\n");
    for (int i = 0; i < count; i++) {
        printf("Sentence: \"%s\" - Sentiment: ", sentences[i].sentence);
        if (sentences[i].sentiment == 1) {
            printf("Positive\n");
        } else if (sentences[i].sentiment == -1) {
            printf("Negative\n");
        } else {
            printf("Neutral\n");
        }
    }

    return 0;
}