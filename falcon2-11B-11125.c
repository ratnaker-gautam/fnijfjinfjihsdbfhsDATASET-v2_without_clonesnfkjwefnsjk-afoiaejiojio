//Falcon2-11B DATASET v1.0 Category: Automated Fortune Teller ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

#define MAX_THREADS 5

typedef struct {
    pthread_t thread_id;
    char *message;
} thread_data;

void* fortune_teller(void* data) {
    thread_data *td = (thread_data*)data;
    srand(time(NULL));
    int random_num = rand() % 100;
    if (random_num < 25) {
        td->message = "You will have a lucky day!";
    } else if (random_num < 50) {
        td->message = "You will meet someone special today!";
    } else if (random_num < 75) {
        td->message = "You will receive good news today!";
    } else {
        td->message = "You will have a bad day!";
    }
    printf("%s\n", td->message);
    pthread_exit(NULL);
}

int main() {
    pthread_t threads[MAX_THREADS];
    thread_data td[MAX_THREADS];
    srand(time(NULL));
    for (int i = 0; i < MAX_THREADS; i++) {
        int random_num = rand() % 100;
        if (random_num < 25) {
            td[i].message = "You will have a lucky day!";
        } else if (random_num < 50) {
            td[i].message = "You will meet someone special today!";
        } else if (random_num < 75) {
            td[i].message = "You will receive good news today!";
        } else {
            td[i].message = "You will have a bad day!";
        }
        td[i].thread_id = pthread_create(&threads[i], NULL, fortune_teller, &td[i]);
    }
    for (int i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }
    return 0;
}