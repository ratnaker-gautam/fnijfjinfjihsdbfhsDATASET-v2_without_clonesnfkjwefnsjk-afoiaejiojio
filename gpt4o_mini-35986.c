//GPT-4o-mini DATASET v1.0 Category: Sentiment analysis tool ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>

#define MAX_TEXT_LENGTH 256
#define MAX_WORDS 100
#define NUM_THREADS 4

// Struct to hold the data for each thread
typedef struct {
    char text[MAX_TEXT_LENGTH];
    char sentiment[MAX_TEXT_LENGTH];
} analysis_data;

// Simple word lists for sentiment analysis
const char *positive_words[] = {"good", "happy", "great", "excellent", "fantastic", "love", NULL};
const char *negative_words[] = {"bad", "sad", "terrible", "awful", "hate", "angry", NULL};

// Function to determine the sentiment of a text
void *analyze_sentiment(void *arg) {
    analysis_data *data = (analysis_data *)arg;
    int pos_count = 0, neg_count = 0;

    // Tokenize the input text
    char *token = strtok(data->text, " ");
    while (token != NULL) {
        for (int i = 0; positive_words[i] != NULL; i++) {
            if (strcasecmp(token, positive_words[i]) == 0) {
                pos_count++;
                break;
            }
        }
        for (int i = 0; negative_words[i] != NULL; i++) {
            if (strcasecmp(token, negative_words[i]) == 0) {
                neg_count++;
                break;
            }
        }
        token = strtok(NULL, " ");
    }

    // Determine overall sentiment
    if (pos_count > neg_count) {
        strcpy(data->sentiment, "Positive");
    } else if (neg_count > pos_count) {
        strcpy(data->sentiment, "Negative");
    } else {
        strcpy(data->sentiment, "Neutral");
    }
    
    pthread_exit(NULL);
}

int main() {
    pthread_t threads[NUM_THREADS];
    analysis_data data[NUM_THREADS];
    char input[MAX_TEXT_LENGTH];

    // Get inputs from the user
    printf("Enter up to %d sentences for sentiment analysis (type 'exit' to end):\n", NUM_THREADS);
    for (int i = 0; i < NUM_THREADS; i++) {
        printf("Input sentence %d: ", i + 1);
        fgets(input, sizeof(input), stdin);
        
        // Remove newline character from the input
        input[strcspn(input, "\n")] = 0;

        if (strcmp(input, "exit") == 0) {
            break;
        }

        // Store the input text in the data structure
        strncpy(data[i].text, input, MAX_TEXT_LENGTH);
        data[i].text[MAX_TEXT_LENGTH - 1] = '\0';  // Ensure null-termination

        // Create a thread to analyze this input
        if (pthread_create(&threads[i], NULL, analyze_sentiment, (void *)&data[i]) != 0) {
            perror("Failed to create thread");
            exit(EXIT_FAILURE);
        }
    }

    // Join threads and print results
    for (int i = 0; i < NUM_THREADS; i++) {
        if (pthread_join(threads[i], NULL) != 0) {
            perror("Failed to join thread");
            exit(EXIT_FAILURE);
        }
        printf("Sentiment of sentence %d: %s\n", i + 1, data[i].sentiment);
    }

    printf("Sentiment analysis complete.\n");
    return 0;
}