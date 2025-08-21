//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <pthread.h>

#define MAX_THREADS 10
#define MAX_PASSWORD_LENGTH 20

typedef struct {
    char password[MAX_PASSWORD_LENGTH];
    int length;
    int strength;
} password_t;

void *check_password_strength(void *arg) {
    password_t *password = (password_t *) arg;
    int i;
    int uppercase = 0;
    int lowercase = 0;
    int digit = 0;
    int special = 0;

    for (i = 0; i < password->length; i++) {
        if (isupper(password->password[i])) {
            uppercase = 1;
        } else if (islower(password->password[i])) {
            lowercase = 1;
        } else if (isdigit(password->password[i])) {
            digit = 1;
        } else {
            special = 1;
        }
    }

    if (password->length < 8) {
        password->strength = 1;
    } else if (password->length >= 8 && password->length < 12) {
        if (uppercase && lowercase && digit) {
            password->strength = 2;
        } else {
            password->strength = 1;
        }
    } else if (password->length >= 12) {
        if (uppercase && lowercase && digit && special) {
            password->strength = 3;
        } else if (uppercase && lowercase && digit) {
            password->strength = 2;
        } else {
            password->strength = 1;
        }
    }

    return NULL;
}

int main() {
    int i;
    pthread_t threads[MAX_THREADS];
    password_t passwords[MAX_THREADS];

    for (i = 0; i < MAX_THREADS; i++) {
        strcpy(passwords[i].password, "password");
        passwords[i].length = strlen(passwords[i].password);
        pthread_create(&threads[i], NULL, check_password_strength, &passwords[i]);
    }

    for (i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
        printf("Password %d strength: %d\n", i+1, passwords[i].strength);
    }

    return 0;
}