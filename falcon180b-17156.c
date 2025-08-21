//Falcon-180B DATASET v1.0 Category: Password management ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>

#define MAX_PASSWORDS 100
#define MAX_PASSWORD_LENGTH 32
#define NUM_THREADS 10

typedef struct {
    char password[MAX_PASSWORD_LENGTH];
    int id;
} Password;

Password passwords[MAX_PASSWORDS];

pthread_t threads[NUM_THREADS];

void *generate_password(void *arg) {
    int i = *(int *) arg;

    for (int j = 0; j < MAX_PASSWORD_LENGTH; j++) {
        passwords[i].password[j] = rand() % 26 + 'a';
    }

    passwords[i].id = i;

    return NULL;
}

int main() {
    int i;

    for (i = 0; i < MAX_PASSWORDS; i++) {
        passwords[i].id = -1;
    }

    for (i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, generate_password, (void *) &i);
    }

    for (i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    for (i = 0; i < MAX_PASSWORDS; i++) {
        printf("Password %d: %s\n", i, passwords[i].password);
    }

    return 0;
}