//GEMINI-pro DATASET v1.0 Category: Password management ; Style: multi-threaded
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PASSWORDS 100
#define MAX_PASSWORD_LEN 256

typedef struct {
    char password[MAX_PASSWORD_LEN];
    int length;
} Password;

pthread_mutex_t lock;
Password passwords[MAX_PASSWORDS];
int num_passwords = 0;

void generate_password(char *password, int length) {
    int i;
    for (i = 0; i < length; i++) {
        password[i] = (rand() % 26) + 'a';
    }
    password[length] = '\0';
}

void *thread_main(void *arg) {
    int i;
    pthread_mutex_lock(&lock);
    for (i = 0; i < 1000; i++) {
        Password password;
        generate_password(password.password, MAX_PASSWORD_LEN);
        password.length = strlen(password.password);
        passwords[num_passwords++] = password;
    }
    pthread_mutex_unlock(&lock);
    return NULL;
}

int main() {
    pthread_t threads[4];
    int i;

    srand(time(NULL));
    pthread_mutex_init(&lock, NULL);

    for (i = 0; i < 4; i++) {
        pthread_create(&threads[i], NULL, thread_main, NULL);
    }

    for (i = 0; i < 4; i++) {
        pthread_join(threads[i], NULL);
    }

    for (i = 0; i < num_passwords; i++) {
        printf("%s\n", passwords[i].password);
    }

    pthread_mutex_destroy(&lock);
    return 0;
}