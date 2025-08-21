//GEMINI-pro DATASET v1.0 Category: Spam Detection System ; Style: multi-threaded
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Spam database
char *spam_words[] = {
    "free", "money", "offer", "win", "click", "subscribe", "unsubscribe", "remove",
    "delete", "stop", "help"
};

// Spam detection function
int is_spam(char *email) {
    for (int i = 0; i < sizeof(spam_words) / sizeof(char *); i++) {
        if (strstr(email, spam_words[i]) != NULL) {
            return 1;
        }
    }
    return 0;
}

// Email thread function
void *email_thread(void *arg) {
    char *email = (char *)arg;

    // Check if the email is spam
    int is_spam_result = is_spam(email);

    // Print the result
    printf("Email '%s' is %s\n", email, is_spam_result ? "spam" : "not spam");

    return NULL;
}

int main() {
    // Create 10 threads
    pthread_t threads[10];

    // Create 10 emails
    char *emails[] = {
        "I won a free trip to Disneyland!",
        "You have been selected to receive a $1000 gift card.",
        "Click here to subscribe to our newsletter.",
        "Unsubscribe from this list by clicking here.",
        "Remove me from your mailing list.",
        "Stop sending me emails.",
        "Help! I'm being spammed!",
        "This is not spam.",
        "I'm not interested in your products.",
        "Please stop sending me emails."
    };

    // Create threads for each email
    for (int i = 0; i < 10; i++) {
        if (pthread_create(&threads[i], NULL, email_thread, emails[i]) != 0) {
            perror("pthread_create");
            return EXIT_FAILURE;
        }
    }

    // Wait for all threads to finish
    for (int i = 0; i < 10; i++) {
        if (pthread_join(threads[i], NULL) != 0) {
            perror("pthread_join");
            return EXIT_FAILURE;
        }
    }

    return EXIT_SUCCESS;
}