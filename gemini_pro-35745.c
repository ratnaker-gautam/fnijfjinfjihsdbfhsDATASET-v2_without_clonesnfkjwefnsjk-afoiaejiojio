//GEMINI-pro DATASET v1.0 Category: Mailing list manager ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

// Mutex to protect the shared data
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

// Condition variable to wait for the list to be non-empty
pthread_cond_t cond_nonempty = PTHREAD_COND_INITIALIZER;

// List of emails
struct email {
    char *email;
    struct email *next;
};

// Head and tail of the list
struct email *head = NULL;
struct email *tail = NULL;

// Function to add an email to the list
void add_email(char *email) {
    // Allocate memory for the new email
    struct email *new_email = malloc(sizeof(struct email));
    if (new_email == NULL) {
        perror("malloc");
        exit(EXIT_FAILURE);
    }
    
    // Initialize the new email
    new_email->email = email;
    new_email->next = NULL;

    // Lock the mutex
    pthread_mutex_lock(&mutex);

    // Add the new email to the tail of the list
    if (tail == NULL) {
        head = new_email;
    } else {
        tail->next = new_email;
    }
    tail = new_email;

    // Signal the condition variable
    pthread_cond_signal(&cond_nonempty);

    // Unlock the mutex
    pthread_mutex_unlock(&mutex);
}

// Function to get an email from the list
char *get_email() {
    // Lock the mutex
    pthread_mutex_lock(&mutex);

    // Wait for the list to be non-empty
    while (head == NULL) {
        pthread_cond_wait(&cond_nonempty, &mutex);
    }

    // Get the first email from the list
    char *email = head->email;
    head = head->next;
    if (head == NULL) {
        tail = NULL;
    }

    // Unlock the mutex
    pthread_mutex_unlock(&mutex);

    // Return the email
    return email;
}

// Function to send an email
void send_email(char *email) {
    // Send the email
    printf("Sending email to %s\n", email);
}

// Function to run the mailing list manager
void *mailing_list_manager(void *arg) {
    while (1) {
        // Get an email from the list
        char *email = get_email();

        // Send the email
        send_email(email);
    }

    return NULL;
}

int main() {
    // Create a thread pool
    pthread_t threads[10];
    for (int i = 0; i < 10; i++) {
        pthread_create(&threads[i], NULL, mailing_list_manager, NULL);
    }

    // Add emails to the list
    add_email("alice@example.com");
    add_email("bob@example.com");
    add_email("charlie@example.com");

    // Join the threads
    for (int i = 0; i < 10; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}