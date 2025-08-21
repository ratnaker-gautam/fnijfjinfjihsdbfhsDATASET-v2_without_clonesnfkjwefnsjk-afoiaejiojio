//Falcon-180B DATASET v1.0 Category: Password management ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <string.h>

#define NUM_THREADS 5
#define MAX_PASSWORD_LENGTH 100
#define MAX_USERS 50

typedef struct {
    char username[20];
    char password[MAX_PASSWORD_LENGTH];
} User;

User users[MAX_USERS];
int numUsers = 0;

void *login(void *arg) {
    char *username = (char *) arg;
    int i;

    for (i = 0; i < numUsers; i++) {
        if (strcmp(users[i].username, username) == 0) {
            if (strcmp(users[i].password, "password") == 0) {
                printf("Login successful for user %s\n", username);
                return NULL;
            } else {
                printf("Incorrect password for user %s\n", username);
                return NULL;
            }
        }
    }

    printf("User %s not found\n", username);
    return NULL;
}

void *registerUser(void *arg) {
    char *username = (char *) arg;
    int i;

    for (i = 0; i < numUsers; i++) {
        if (strcmp(users[i].username, username) == 0) {
            printf("User %s already exists\n", username);
            return NULL;
        }
    }

    strcpy(users[numUsers].username, username);
    strcpy(users[numUsers].password, "password");
    numUsers++;

    printf("User %s registered successfully\n", username);
    return NULL;
}

int main() {
    int i;
    pthread_t threads[NUM_THREADS];

    for (i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, login, (void *) "user1");
    }

    for (i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}