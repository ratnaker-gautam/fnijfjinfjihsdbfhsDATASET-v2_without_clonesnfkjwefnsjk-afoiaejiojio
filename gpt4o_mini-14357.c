//GPT-4o-mini DATASET v1.0 Category: Sentiment analysis tool ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <unistd.h>

#define MAX_SENTENCES 100
#define MAX_LENGTH 256
#define POSITIVE "happy good awesome excellent love"
#define NEGATIVE "sad bad terrible horrible hate"

typedef struct {
    char sentence[MAX_LENGTH];
    int index;
} SentenceTask;

void *analyze_sentiment(void *arg) {
    SentenceTask *task = (SentenceTask *)arg;
    int positive_count = 0;
    int negative_count = 0;

    // Tokenize the sentence
    char *token = strtok(task->sentence, " ");
    while (token != NULL) {
        if (strstr(POSITIVE, token) != NULL) {
            positive_count++;
        }
        if (strstr(NEGATIVE, token) != NULL) {
            negative_count++;
        }
        token = strtok(NULL, " ");
    }

    // Determine sentiment
    if (positive_count > negative_count) {
        printf("Sentence %d: Positive sentiment detected.\n", task->index);
    } else if (negative_count > positive_count) {
        printf("Sentence %d: Negative sentiment detected.\n", task->index);
    } else {
        printf("Sentence %d: Neutral sentiment detected.\n", task->index);
    }
    
    return NULL;
}

int main() {
    pthread_t threads[MAX_SENTENCES];
    SentenceTask tasks[MAX_SENTENCES];
    int sentence_count = 0;

    printf("Enter sentences for sentiment analysis (type 'exit' to finish):\n");

    while (1) {
        if (sentence_count >= MAX_SENTENCES) {
            printf("Maximum number of sentences reached.\n");
            break;
        }

        // Read input
        char input[MAX_LENGTH];
        fgets(input, sizeof(input), stdin);
        input[strcspn(input, "\n")] = '\0'; // Remove newline character
        
        if (strcmp(input, "exit") == 0) {
            break;
        }

        strcpy(tasks[sentence_count].sentence, input);
        tasks[sentence_count].index = sentence_count;

        // Create a thread to analyze sentiment
        if (pthread_create(&threads[sentence_count], NULL, analyze_sentiment, (void *)&tasks[sentence_count]) != 0) {
            fprintf(stderr, "Error creating thread for sentence %d\n", sentence_count);
            exit(1);
        }

        sentence_count++;
    }

    // Wait for all threads to complete
    for (int i = 0; i < sentence_count; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("Sentiment analysis completed.\n");
    return 0;
}