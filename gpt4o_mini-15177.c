//GPT-4o-mini DATASET v1.0 Category: Mailing list manager ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <unistd.h>

#define MAX_EMAILS 100
#define MAX_EMAIL_LENGTH 100
#define MAX_MESSAGE_LENGTH 256

typedef struct {
    char emails[MAX_EMAILS][MAX_EMAIL_LENGTH];
    int count;
    pthread_mutex_t mutex;
} MailingList;

typedef struct {
    MailingList *list;
    char message[MAX_MESSAGE_LENGTH];
} SendMessageArgs;

void *send_message(void *args) {
    SendMessageArgs *send_args = (SendMessageArgs *)args;
    MailingList *list = send_args->list;

    pthread_mutex_lock(&list->mutex);
    for (int i = 0; i < list->count; i++) {
        printf("Sending message to %s: %s\n", list->emails[i], send_args->message);
        // Simulate time taken to send an email
        usleep(500000);
    }
    pthread_mutex_unlock(&list->mutex);
    
    free(send_args);
    return NULL;
}

void initialize_mailing_list(MailingList *list) {
    list->count = 0;
    pthread_mutex_init(&list->mutex, NULL);
}

void add_email(MailingList *list, const char *email) {
    pthread_mutex_lock(&list->mutex);
    if (list->count < MAX_EMAILS) {
        strncpy(list->emails[list->count], email, MAX_EMAIL_LENGTH);
        list->emails[list->count][MAX_EMAIL_LENGTH - 1] = '\0'; // Ensure null termination
        list->count++;
        printf("Added email: %s\n", email);
    } else {
        printf("Mailing list is full, cannot add email: %s\n", email);
    }
    pthread_mutex_unlock(&list->mutex);
}

void cleanup_mailing_list(MailingList *list) {
    pthread_mutex_destroy(&list->mutex);
}

int main() {
    MailingList mailing_list;
    initialize_mailing_list(&mailing_list);

    // Add some emails to the mailing list
    add_email(&mailing_list, "user1@example.com");
    add_email(&mailing_list, "user2@example.com");
    add_email(&mailing_list, "user3@example.com");

    // Prepare to send a message
    char message[MAX_MESSAGE_LENGTH];
    snprintf(message, MAX_MESSAGE_LENGTH, "Hello, this is a test email!");

    // Create a new thread to send the email
    pthread_t send_thread;
    SendMessageArgs *args = malloc(sizeof(SendMessageArgs));
    args->list = &mailing_list;
    strncpy(args->message, message, MAX_MESSAGE_LENGTH);
    
    if (pthread_create(&send_thread, NULL, send_message, args) != 0) {
        perror("Failed to create thread");
        cleanup_mailing_list(&mailing_list);
        return 1;
    }

    // Wait for the thread to finish
    pthread_join(send_thread, NULL);
    
    // Cleanup
    cleanup_mailing_list(&mailing_list);
    return 0;
}