//Falcon-180B DATASET v1.0 Category: Mailing list manager ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include <pthread.h>

#define MAX_SUBSCRIBERS 100
#define MAX_EMAILS 1000
#define MAX_THREADS 10
#define EMAIL_LENGTH 100

typedef struct {
    char name[EMAIL_LENGTH];
    char email[EMAIL_LENGTH];
} subscriber;

subscriber subscribers[MAX_SUBSCRIBERS];
int num_subscribers = 0;

pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

void add_subscriber(char* name, char* email) {
    pthread_mutex_lock(&mutex);
    for (int i = 0; i < num_subscribers; i++) {
        if (strcmp(subscribers[i].email, email) == 0) {
            printf("Subscriber already exists.\n");
            pthread_mutex_unlock(&mutex);
            return;
        }
    }
    strcpy(subscribers[num_subscribers].name, name);
    strcpy(subscribers[num_subscribers].email, email);
    num_subscribers++;
    printf("Subscriber added.\n");
    pthread_mutex_unlock(&mutex);
}

void send_email(char* subject, char* body, char* recipient) {
    printf("Sending email to %s...\n", recipient);
}

void* thread_send_emails(void* arg) {
    char* subject = (char*) arg;
    for (int i = 0; i < num_subscribers; i++) {
        send_email(subject, "Hello, World!", subscribers[i].email);
    }
    return NULL;
}

int main() {
    srand(time(NULL));
    add_subscriber("John Doe", "john.doe@example.com");
    add_subscriber("Jane Smith", "jane.smith@example.com");
    char* subject = "Test Email";
    pthread_t threads[MAX_THREADS];
    for (int i = 0; i < MAX_THREADS; i++) {
        pthread_create(&threads[i], NULL, thread_send_emails, (void*) subject);
    }
    for (int i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }
    return 0;
}