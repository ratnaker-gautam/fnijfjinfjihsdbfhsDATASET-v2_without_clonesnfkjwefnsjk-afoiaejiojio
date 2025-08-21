//Falcon-180B DATASET v1.0 Category: Secure Password Generator ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include <pthread.h>

#define MAX_THREADS 10
#define MAX_PASSWORD_LENGTH 20

struct thread_data {
    char password[MAX_PASSWORD_LENGTH + 1];
    int index;
};

void *generate_password(void *arg) {
    struct thread_data *data = (struct thread_data *) arg;
    int i, j;
    char charset[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789!@#$%^&*()_-+=<>,.?/:;{}[]\\|";

    srand(time(NULL));

    for (i = 0; i < MAX_PASSWORD_LENGTH; i++) {
        data->password[i] = charset[rand() % strlen(charset)];
    }

    data->password[MAX_PASSWORD_LENGTH] = '\0';

    printf("Thread %d generated password: %s\n", data->index, data->password);

    pthread_exit(0);
}

int main() {
    pthread_t threads[MAX_THREADS];
    struct thread_data thread_data[MAX_THREADS];
    int i, rc;

    for (i = 0; i < MAX_THREADS; i++) {
        thread_data[i].index = i;
        rc = pthread_create(&threads[i], NULL, generate_password, (void *) &thread_data[i]);
        if (rc) {
            printf("Error: unable to create thread, %d\n", rc);
            exit(-1);
        }
    }

    for (i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}