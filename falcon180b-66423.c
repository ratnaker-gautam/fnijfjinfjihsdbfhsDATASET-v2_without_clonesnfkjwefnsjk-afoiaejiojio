//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <pthread.h>

#define NUM_THREADS 4

typedef struct {
    char *password;
    int strength;
} password_data;

void *check_password_strength(void *arg) {
    password_data *data = (password_data *) arg;
    int length = strlen(data->password);
    int uppercase = 0, lowercase = 0, digits = 0, special = 0;

    for (int i = 0; i < length; i++) {
        char c = tolower(data->password[i]);

        if (isalpha(c)) {
            if (isupper(c)) {
                uppercase = 1;
            } else {
                lowercase = 1;
            }
        } else if (isdigit(c)) {
            digits = 1;
        } else {
            special = 1;
        }
    }

    if (length < 8) {
        data->strength = 0;
    } else if (length < 12) {
        data->strength = 1;
    } else if (length < 16) {
        data->strength = 2;
    } else {
        data->strength = 3;
    }

    if (uppercase && lowercase && digits && special) {
        data->strength++;
    }

    pthread_exit(0);
}

int main() {
    pthread_t threads[NUM_THREADS];
    password_data data[NUM_THREADS];

    for (int i = 0; i < NUM_THREADS; i++) {
        data[i].password = (char *) malloc(100 * sizeof(char));
        data[i].strength = 0;

        sprintf(data[i].password, "password_%d", i);
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, check_password_strength, (void *) &data[i]);
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        printf("Password %d strength: %d\n", i, data[i].strength);
        free(data[i].password);
    }

    return 0;
}