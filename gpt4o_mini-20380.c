//GPT-4o-mini DATASET v1.0 Category: Sentiment analysis tool ; Style: multiplayer
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <pthread.h>

#define MAX_USERS 5
#define MAX_MESSAGE_LENGTH 256

char* positive_keywords[] = {"good", "happy", "excellent", "great", "love", NULL};
char* negative_keywords[] = {"bad", "sad", "terrible", "hate", "angry", NULL};

// Function to analyze the sentiment of a given message.
const char* analyze_sentiment(const char* message) {
    int positive_count = 0;
    int negative_count = 0;

    for (int i = 0; positive_keywords[i] != NULL; i++) {
        if (strstr(message, positive_keywords[i]) != NULL) {
            positive_count++;
        }
    }

    for (int i = 0; negative_keywords[i] != NULL; i++) {
        if (strstr(message, negative_keywords[i]) != NULL) {
            negative_count++;
        }
    }

    if (positive_count > negative_count) {
        return "Positive Sentiment";
    } else if (negative_count > positive_count) {
        return "Negative Sentiment";
    } else {
        return "Neutral Sentiment";
    }
}

// Thread function for each user
void* user_input(void* arg) {
    int user_id = *(int*)arg;
    char message[MAX_MESSAGE_LENGTH];

    printf("User %d, please enter your message (type 'exit' to leave):\n", user_id);
    while (1) {
        printf("User %d: ", user_id);
        fgets(message, MAX_MESSAGE_LENGTH, stdin);
        
        // Remove newline character from input
        message[strcspn(message, "\n")] = 0;

        if (strcmp(message, "exit") == 0) {
            printf("User %d has exited.\n", user_id);
            break;
        }

        const char* sentiment = analyze_sentiment(message);
        printf("Sentiment Analysis: %s\n", sentiment);
    }
    return NULL;
}

int main() {
    pthread_t users[MAX_USERS];
    int user_ids[MAX_USERS];

    printf("Welcome to the Multiplayer Sentiment Analysis Tool!\n");
    for (int i = 0; i < MAX_USERS; i++) {
        user_ids[i] = i + 1;
        if (pthread_create(&users[i], NULL, user_input, &user_ids[i]) != 0) {
            perror("Failed to create user thread");
            return 1;
        }
    }

    // Wait for all threads to finish
    for (int i = 0; i < MAX_USERS; i++) {
        pthread_join(users[i], NULL);
    }

    printf("All users have exited. Thank you for using the Sentiment Analysis Tool!\n");
    return 0;
}