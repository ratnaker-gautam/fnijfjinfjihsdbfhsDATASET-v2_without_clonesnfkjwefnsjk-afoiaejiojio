//Falcon-180B DATASET v1.0 Category: Sentiment analysis tool ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <ctype.h>

#define MAX_THREADS 10
#define MAX_SENTENCE_LENGTH 1000

// Mutex for protecting access to shared variables
pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;

// Condition variable for signaling threads
pthread_cond_t cond = PTHREAD_COND_INITIALIZER;

// Array of threads
pthread_t threads[MAX_THREADS];

// Number of threads currently running
int num_threads = 0;

// Function for computing sentiment of a sentence
void *compute_sentiment(void *arg) {
    char *sentence = (char *) arg;
    int length = strlen(sentence);

    // Initialize sentiment score
    int score = 0;

    // Loop through each character in the sentence
    for (int i = 0; i < length; i++) {
        // Convert character to lowercase
        char ch = tolower(sentence[i]);

        // Check if character is a letter
        if (isalpha(ch)) {
            // Increment sentiment score if character is positive
            if (ch >= 'a' && ch <= 'z') {
                score++;
            }
            // Decrement sentiment score if character is negative
            else if (ch >= 'a' && ch <= 'z') {
                score--;
            }
        }
    }

    // Print sentiment score
    printf("Sentiment score for \"%s\": %d\n", sentence, score);

    // Exit thread
    pthread_exit(NULL);
}

// Function for creating threads
void create_threads(char *sentence) {
    // Split sentence into words
    char *token = strtok(sentence, " ");
    while (token!= NULL) {
        // Create new thread for each word
        pthread_create(&threads[num_threads], NULL, compute_sentiment, token);
        num_threads++;

        // Get next word
        token = strtok(NULL, " ");
    }
}

// Main function
int main() {
    // Read input sentence from user
    char sentence[MAX_SENTENCE_LENGTH];
    printf("Enter a sentence: ");
    fgets(sentence, MAX_SENTENCE_LENGTH, stdin);

    // Remove newline character from input
    sentence[strcspn(sentence, "\n")] = '\0';

    // Create threads for each word in the sentence
    create_threads(sentence);

    // Join all threads
    for (int i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}