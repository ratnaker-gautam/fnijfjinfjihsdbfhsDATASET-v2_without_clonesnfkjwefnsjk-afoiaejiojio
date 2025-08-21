//GEMINI-pro DATASET v1.0 Category: Mailing list manager ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>

#define MAILING_LIST_SIZE 10000

// The mailing list
struct mailing_list {
    char *emails[MAILING_LIST_SIZE];
    int num_emails;
};

// The mutex lock for the mailing list
pthread_mutex_t mailing_list_lock;

// The condition variable for the mailing list
pthread_cond_t mailing_list_cond;

// Initialize the mailing list
void mailing_list_init(struct mailing_list *list) {
    list->num_emails = 0;
    pthread_mutex_init(&mailing_list_lock, NULL);
    pthread_cond_init(&mailing_list_cond, NULL);
}

// Add an email to the mailing list
void mailing_list_add(struct mailing_list *list, char *email) {
    pthread_mutex_lock(&mailing_list_lock);
    list->emails[list->num_emails] = malloc(strlen(email) + 1);
    strcpy(list->emails[list->num_emails], email);
    list->num_emails++;
    pthread_cond_broadcast(&mailing_list_cond);
    pthread_mutex_unlock(&mailing_list_lock);
}

// Remove an email from the mailing list
void mailing_list_remove(struct mailing_list *list, char *email) {
    pthread_mutex_lock(&mailing_list_lock);
    for (int i = 0; i < list->num_emails; i++) {
        if (strcmp(list->emails[i], email) == 0) {
            free(list->emails[i]);
            for (int j = i; j < list->num_emails - 1; j++) {
                list->emails[j] = list->emails[j + 1];
            }
            list->num_emails--;
            pthread_cond_broadcast(&mailing_list_cond);
            break;
        }
    }
    pthread_mutex_unlock(&mailing_list_lock);
}

// Send an email to all subscribers on the mailing list
void mailing_list_send_email(struct mailing_list *list, char *subject, char *body) {
    pthread_mutex_lock(&mailing_list_lock);
    for (int i = 0; i < list->num_emails; i++) {
        printf("Sending email to %s\n", list->emails[i]);
    }
    pthread_mutex_unlock(&mailing_list_lock);
}

// Wait for the mailing list to have at least one subscriber
void mailing_list_wait_for_subscriber(struct mailing_list *list) {
    pthread_mutex_lock(&mailing_list_lock);
    while (list->num_emails == 0) {
        pthread_cond_wait(&mailing_list_cond, &mailing_list_lock);
    }
    pthread_mutex_unlock(&mailing_list_lock);
}

// Destroy the mailing list
void mailing_list_destroy(struct mailing_list *list) {
    pthread_mutex_lock(&mailing_list_lock);
    for (int i = 0; i < list->num_emails; i++) {
        free(list->emails[i]);
    }
    pthread_mutex_destroy(&mailing_list_lock);
    pthread_cond_destroy(&mailing_list_cond);
}

// The main function
int main() {
    // Initialize the mailing list
    struct mailing_list list;
    mailing_list_init(&list);

    // Add some emails to the mailing list
    mailing_list_add(&list, "john@doe.com");
    mailing_list_add(&list, "jane@doe.com");
    mailing_list_add(&list, "bob@smith.com");

    // Wait for the mailing list to have at least one subscriber
    mailing_list_wait_for_subscriber(&list);

    // Send an email to all subscribers on the mailing list
    mailing_list_send_email(&list, "Hello", "This is an email from the mailing list.");

    // Destroy the mailing list
    mailing_list_destroy(&list);

    return 0;
}