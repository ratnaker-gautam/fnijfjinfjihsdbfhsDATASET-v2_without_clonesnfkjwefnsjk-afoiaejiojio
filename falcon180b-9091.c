//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <pthread.h>

#define MAX_THREADS 10
#define MAX_PASSWORD_LENGTH 50

typedef struct {
    char password[MAX_PASSWORD_LENGTH];
    int length;
} Password;

void *check_password_strength(void *arg) {
    Password *password = (Password *) arg;
    int i;
    int uppercase = 0;
    int lowercase = 0;
    int number = 0;
    int special = 0;
    int length = strlen(password->password);

    for (i = 0; i < length; i++) {
        if (isupper(password->password[i])) {
            uppercase = 1;
        } else if (islower(password->password[i])) {
            lowercase = 1;
        } else if (isdigit(password->password[i])) {
            number = 1;
        } else if (ispunct(password->password[i])) {
            special = 1;
        }
    }

    if (length >= 8 && uppercase && lowercase && number && special) {
        printf("Password '%s' is strong.\n", password->password);
    } else {
        printf("Password '%s' is weak.\n", password->password);
    }

    return NULL;
}

int main() {
    pthread_t threads[MAX_THREADS];
    Password passwords[MAX_THREADS];
    int i;

    for (i = 0; i < MAX_THREADS; i++) {
        strcpy(passwords[i].password, "password");
        passwords[i].length = strlen(passwords[i].password);
    }

    for (i = 0; i < MAX_THREADS; i++) {
        pthread_create(&threads[i], NULL, check_password_strength, &passwords[i]);
    }

    for (i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}