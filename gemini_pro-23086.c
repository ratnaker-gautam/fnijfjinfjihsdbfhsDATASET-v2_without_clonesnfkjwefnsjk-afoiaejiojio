//GEMINI-pro DATASET v1.0 Category: Threading Library Implementation ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NUM_THREADS   2

static pthread_mutex_t lock;
static pthread_cond_t cond;

static char *messages[] = {"I love you.", "I love you too."};

static int turn = 0;

static void* romeo(void *args) {
    int i = 0;
    while (i < NUM_THREADS) {
        pthread_mutex_lock(&lock);
        while (turn != 0) {
            pthread_cond_wait(&cond, &lock);
        }
        printf("Romeo: %s\n", messages[i]);
        turn = 1;
        pthread_cond_broadcast(&cond);
        pthread_mutex_unlock(&lock);
        i++;
    }
    return NULL;
}

static void* juliet(void *args) {
    int i = 1;
    while (i < NUM_THREADS) {
        pthread_mutex_lock(&lock);
        while (turn != 1) {
            pthread_cond_wait(&cond, &lock);
        }
        printf("Juliet: %s\n", messages[i]);
        turn = 0;
        pthread_cond_broadcast(&cond);
        pthread_mutex_unlock(&lock);
        i++;
    }
    return NULL;
}

int main(void) {
    pthread_t threads[NUM_THREADS];
    
    pthread_mutex_init(&lock, NULL);
    pthread_cond_init(&cond, NULL);
    
    pthread_create(&threads[0], NULL, romeo, NULL);
    pthread_create(&threads[1], NULL, juliet, NULL);

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    pthread_mutex_destroy(&lock);
    pthread_cond_destroy(&cond);
    
    return 0;
}