//GEMINI-pro DATASET v1.0 Category: Mailing list manager ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <string.h>

// Define the maximum number of subscribers
#define MAX_SUBSCRIBERS 100

// Define the structure of a subscriber
typedef struct subscriber {
    char name[100];
    char email[100];
} subscriber_t;

// Define the structure of a mailing list
typedef struct mailing_list {
    subscriber_t subscribers[MAX_SUBSCRIBERS];
    int num_subscribers;
} mailing_list_t;

// Define the mutex that will protect the mailing list
pthread_mutex_t mailing_list_mutex = PTHREAD_MUTEX_INITIALIZER;

// Define the condition variable that will be used to signal when the mailing list is updated
pthread_cond_t mailing_list_cond = PTHREAD_COND_INITIALIZER;

// Define the thread function that will be used to send emails to the subscribers
void *send_email_thread(void *arg) {
    // Get the mailing list from the argument
    mailing_list_t *mailing_list = (mailing_list_t *)arg;

    // Lock the mailing list
    pthread_mutex_lock(&mailing_list_mutex);

    // Wait until the mailing list is updated
    pthread_cond_wait(&mailing_list_cond, &mailing_list_mutex);

    // Send emails to all of the subscribers
    for (int i = 0; i < mailing_list->num_subscribers; i++) {
        printf("Sending email to %s at %s\n", mailing_list->subscribers[i].name, mailing_list->subscribers[i].email);
    }

    // Unlock the mailing list
    pthread_mutex_unlock(&mailing_list_mutex);

    return NULL;
}

int main() {
    // Create a mailing list
    mailing_list_t mailing_list;

    // Initialize the mailing list
    mailing_list.num_subscribers = 0;

    // Add some subscribers to the mailing list
    subscriber_t subscriber1 = {"John Doe", "john.doe@example.com"};
    mailing_list.subscribers[mailing_list.num_subscribers++] = subscriber1;
    subscriber_t subscriber2 = {"Jane Doe", "jane.doe@example.com"};
    mailing_list.subscribers[mailing_list.num_subscribers++] = subscriber2;

    // Create a thread to send emails to the subscribers
    pthread_t thread;
    pthread_create(&thread, NULL, send_email_thread, &mailing_list);

    // Wait for the thread to finish
    pthread_join(thread, NULL);

    return 0;
}