//Falcon-180B DATASET v1.0 Category: Password management ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>

#define MAX_THREADS 10
#define MAX_PASSWORDS 100

struct password {
    char* username;
    char* password;
};

pthread_mutex_t lock;
int num_threads = 0;
int num_passwords = 0;
struct password passwords[MAX_PASSWORDS];

void* thread_func(void* arg) {
    char* username = (char*) arg;

    pthread_mutex_lock(&lock);
    num_threads++;
    pthread_mutex_unlock(&lock);

    printf("Thread %d started for user %s\n", num_threads - 1, username);

    // Simulate some work
    sleep(1);

    pthread_mutex_lock(&lock);
    num_threads--;
    pthread_mutex_unlock(&lock);

    printf("Thread %d finished for user %s\n", num_threads, username);
    return NULL;
}

int main() {
    pthread_t threads[MAX_THREADS];
    char* usernames[MAX_THREADS] = {"user1", "user2", "user3", "user4", "user5"};

    printf("Starting %d threads...\n", MAX_THREADS);

    for (int i = 0; i < MAX_THREADS; i++) {
        pthread_create(&threads[i], NULL, thread_func, (void*) usernames[i]);
    }

    for (int i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("All threads finished.\n");
    return 0;
}