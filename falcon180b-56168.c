//Falcon-180B DATASET v1.0 Category: Secure Password Generator ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include <math.h>
#include <pthread.h>
#include <semaphore.h>

#define MAX_PASSWORD_LENGTH 20
#define NUM_THREADS 10

struct thread_data {
    char password[MAX_PASSWORD_LENGTH];
    int id;
};

sem_t mutex;

void *generate_password(void *arg) {
    struct thread_data *data = arg;
    int id = data->id;

    char *chars = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789!@#$%^&*()_+";
    int chars_len = strlen(chars);

    srand(time(NULL) + id);

    for (int i = 0; i < MAX_PASSWORD_LENGTH; i++) {
        data->password[i] = chars[rand() % chars_len];
    }

    sem_post(&mutex);

    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];
    struct thread_data data[NUM_THREADS];

    srand(time(NULL));

    for (int i = 0; i < NUM_THREADS; i++) {
        data[i].id = i;
        pthread_create(&threads[i], NULL, generate_password, &data[i]);
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("Passwords generated:\n");
    for (int i = 0; i < NUM_THREADS; i++) {
        printf("Thread %d: %s\n", i, data[i].password);
    }

    return 0;
}