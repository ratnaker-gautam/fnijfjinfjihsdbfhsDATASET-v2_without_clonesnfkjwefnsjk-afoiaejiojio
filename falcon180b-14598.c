//Falcon-180B DATASET v1.0 Category: Searching algorithm ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define MAX_THREADS 100
#define MAX_NUMBERS 1000

int nums[MAX_NUMBERS];
int num_count;
pthread_mutex_t count_mutex;

void* search_thread(void* arg) {
    int num = *(int*) arg;
    int found = 0;

    pthread_mutex_lock(&count_mutex);
    num_count++;
    pthread_mutex_unlock(&count_mutex);

    for (int i = 0; i < num_count; i++) {
        if (nums[i] == num) {
            found = 1;
            break;
        }
    }

    if (found) {
        printf("Thread %d found number %d\n", num, num);
    } else {
        printf("Thread %d did not find number %d\n", num, num);
    }

    return NULL;
}

int main() {
    int i;

    pthread_mutex_init(&count_mutex, NULL);

    for (i = 0; i < MAX_NUMBERS; i++) {
        nums[i] = rand() % 1000;
    }

    num_count = 0;

    for (i = 0; i < MAX_THREADS; i++) {
        pthread_t thread_id;
        int num = rand() % 1000;

        pthread_create(&thread_id, NULL, search_thread, &num);
    }

    for (i = 0; i < MAX_THREADS; i++) {
        pthread_join(NULL, NULL);
    }

    pthread_mutex_destroy(&count_mutex);

    return 0;
}