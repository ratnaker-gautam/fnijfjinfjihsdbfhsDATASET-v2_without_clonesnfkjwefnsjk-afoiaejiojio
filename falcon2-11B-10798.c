//Falcon2-11B DATASET v1.0 Category: Spam Detection System ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t condition = PTHREAD_COND_INITIALIZER;

#define MAX_SPAM 100

void* detect_spam(void* arg) {
    int spam_count = 0;
    char* email = (char*)arg;

    while (1) {
        pthread_mutex_lock(&mutex);

        if (spam_count < MAX_SPAM) {
            printf("%s is a spam email.\n", email);
            pthread_mutex_unlock(&mutex);
            break;
        }

        pthread_cond_wait(&condition, &mutex);

        if (spam_count < MAX_SPAM) {
            printf("%s is not a spam email.\n", email);
            pthread_mutex_unlock(&mutex);
            break;
        }

        pthread_mutex_unlock(&mutex);
    }

    pthread_exit(NULL);
}

int main() {
    char* emails[10] = { "spam1@example.com", "spam2@example.com", "spam3@example.com", "spam4@example.com", "spam5@example.com", "spam6@example.com", "spam7@example.com", "spam8@example.com", "spam9@example.com", "spam10@example.com" };
    int num_emails = sizeof(emails) / sizeof(emails[0]);

    pthread_t threads[num_emails];
    pthread_attr_t attr;
    pthread_attr_init(&attr);

    for (int i = 0; i < num_emails; i++) {
        pthread_create(&threads[i], &attr, detect_spam, (void*)&emails[i]);
    }

    for (int i = 0; i < num_emails; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}