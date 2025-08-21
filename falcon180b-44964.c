//Falcon-180B DATASET v1.0 Category: Password management ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <string.h>

#define MAX_THREADS 10
#define MAX_PASSWORDS 100

typedef struct {
    char password[50];
    int length;
} password_t;

password_t passwords[MAX_PASSWORDS];
int num_passwords = 0;

void *generate_password(void *arg) {
    int i, j;
    char charset[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789!@#$%^&*()_+";
    int charset_len = strlen(charset);
    password_t *password = (password_t *)arg;

    srand(time(NULL));

    for (i = 0; i < password->length; i++) {
        password->password[i] = charset[rand() % charset_len];
    }

    pthread_exit(NULL);
}

int main() {
    int i, j, rc;
    pthread_t threads[MAX_THREADS];

    for (i = 0; i < MAX_PASSWORDS; i++) {
        passwords[i].length = 0;
    }

    while (1) {
        printf("Enter number of passwords to generate: ");
        scanf("%d", &num_passwords);

        if (num_passwords <= 0 || num_passwords > MAX_PASSWORDS) {
            printf("Invalid number of passwords.\n");
            continue;
        }

        printf("Enter length of passwords: ");
        scanf("%d", &passwords[0].length);

        for (i = 1; i < num_passwords; i++) {
            passwords[i].length = passwords[0].length;
        }

        for (i = 0; i < num_passwords; i++) {
            rc = pthread_create(&threads[i], NULL, generate_password, (void *)&passwords[i]);

            if (rc) {
                printf("Error creating thread: %d\n", rc);
                exit(1);
            }
        }

        for (i = 0; i < num_passwords; i++) {
            pthread_join(threads[i], NULL);
        }

        printf("Passwords generated:\n");

        for (i = 0; i < num_passwords; i++) {
            printf("Password %d: %s\n", i+1, passwords[i].password);
        }
    }

    return 0;
}