//Falcon-180B DATASET v1.0 Category: Password management ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define MAX_PASSWORDS 100
#define MAX_PASSWORD_LENGTH 20
#define NUM_THREADS 4

typedef struct {
    char password[MAX_PASSWORD_LENGTH];
    int length;
} Password;

Password passwords[MAX_PASSWORDS];
pthread_mutex_t mutex;
int num_passwords = 0;

void *generate_password(void *arg) {
    int i;
    char ch;

    for (i = 0; i < MAX_PASSWORD_LENGTH; i++) {
        ch = 'a' + rand() % 26;
        passwords[num_passwords].password[i] = ch;
    }
    passwords[num_passwords].length = MAX_PASSWORD_LENGTH;

    pthread_mutex_lock(&mutex);
    num_passwords++;
    pthread_mutex_unlock(&mutex);

    pthread_exit(NULL);
}

int main() {
    int i;
    pthread_t threads[NUM_THREADS];

    pthread_mutex_init(&mutex, NULL);

    for (i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, generate_password, NULL);
    }

    for (i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    for (i = 0; i < num_passwords; i++) {
        printf("Password %d: %s\n", i+1, passwords[i].password);
    }

    return 0;
}