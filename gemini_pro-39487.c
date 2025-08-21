//GEMINI-pro DATASET v1.0 Category: Automated Fortune Teller ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>

typedef struct {
    int index;
    char *fortune;
} fortune_t;

fortune_t fortunes[] = {
    { 0, "You will have a great day!" },
    { 1, "You will meet someone special." },
    { 2, "You will get a promotion at work." },
    { 3, "You will win the lottery!" },
    { 4, "You will find true love." },
    { 5, "You will have a long and happy life." },
    { 6, "You will be successful in everything you do." },
    { 7, "You will make a difference in the world." },
    { 8, "You will be happy and content." },
    { 9, "You will be loved and cherished." },
};

pthread_mutex_t mutex;
int next_index = 0;

void *get_fortune(void *arg) {
    int index;

    pthread_mutex_lock(&mutex);
    index = next_index++;
    pthread_mutex_unlock(&mutex);

    return fortunes[index].fortune;
}

int main() {
    pthread_t threads[10];
    char *fortunes[10];
    int i;

    pthread_mutex_init(&mutex, NULL);

    for (i = 0; i < 10; i++) {
        pthread_create(&threads[i], NULL, get_fortune, NULL);
    }

    for (i = 0; i < 10; i++) {
        pthread_join(threads[i], (void **) &fortunes[i]);
    }

    for (i = 0; i < 10; i++) {
        printf("%s\n", fortunes[i]);
    }

    pthread_mutex_destroy(&mutex);

    return 0;
}