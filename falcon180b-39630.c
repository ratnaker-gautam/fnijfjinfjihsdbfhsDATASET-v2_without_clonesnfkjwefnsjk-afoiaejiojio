//Falcon-180B DATASET v1.0 Category: Password management ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define MAX_THREADS 10
#define MAX_PASSWORDS 100

typedef struct {
    char *password;
    int length;
} Password;

Password passwords[MAX_PASSWORDS];
int num_passwords = 0;

pthread_mutex_t password_mutex = PTHREAD_MUTEX_INITIALIZER;

void *generate_password(void *arg) {
    int i;
    char password[16];

    for (i = 0; i < 16; i++) {
        password[i] = 'a' + rand() % 26;
    }
    password[15] = '\0';

    pthread_mutex_lock(&password_mutex);
    passwords[num_passwords].password = strdup(password);
    passwords[num_passwords].length = 16;
    num_passwords++;
    pthread_mutex_unlock(&password_mutex);

    return NULL;
}

int main() {
    int i;
    pthread_t threads[MAX_THREADS];

    for (i = 0; i < MAX_THREADS; i++) {
        pthread_create(&threads[i], NULL, generate_password, NULL);
    }

    for (i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    for (i = 0; i < num_passwords; i++) {
        printf("Password %d: %s\n", i, passwords[i].password);
    }

    return 0;
}