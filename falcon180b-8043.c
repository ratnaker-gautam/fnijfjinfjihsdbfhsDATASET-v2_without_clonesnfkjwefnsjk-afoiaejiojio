//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <time.h>

#define MAX_THREADS 5
#define MAX_PASSWORD_LENGTH 64

typedef struct {
    char password[MAX_PASSWORD_LENGTH];
    int length;
} Password;

void *check_password_strength(void *arg) {
    Password *password = (Password *) arg;
    int i;
    int uppercase = 0;
    int lowercase = 0;
    int digit = 0;
    int special = 0;
    int length = strlen(password->password);

    for (i = 0; i < length; i++) {
        if (isupper(password->password[i])) {
            uppercase = 1;
        } else if (islower(password->password[i])) {
            lowercase = 1;
        } else if (isdigit(password->password[i])) {
            digit = 1;
        } else if (password->password[i] == '!' ||
                   password->password[i] == '@' ||
                   password->password[i] == '#' ||
                   password->password[i] == '$' ||
                   password->password[i] == '%' ||
                   password->password[i] == '^' ||
                   password->password[i] == '&' ||
                   password->password[i] == '*') {
            special = 1;
        }
    }

    if (length >= 8 && uppercase && lowercase && digit && special) {
        printf("Password is strong\n");
    } else {
        printf("Password is weak\n");
    }

    pthread_exit(0);
}

int main() {
    pthread_t threads[MAX_THREADS];
    int i, rc;
    Password passwords[MAX_THREADS];

    srand(time(NULL));

    for (i = 0; i < MAX_THREADS; i++) {
        passwords[i].length = rand() % MAX_PASSWORD_LENGTH + 8;
        passwords[i].password[0] = '\0';

        int j;
        for (j = 0; j < passwords[i].length; j++) {
            passwords[i].password[j] = rand() % 26 + 'a';
        }

        rc = pthread_create(&threads[i], NULL, check_password_strength, &passwords[i]);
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