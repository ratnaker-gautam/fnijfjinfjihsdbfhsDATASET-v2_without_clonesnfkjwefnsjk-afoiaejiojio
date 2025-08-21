//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>

#define MAX_EMAIL_LENGTH 1024
#define MAX_THREADS 10
#define SPAM_THRESHOLD 5

typedef struct {
    char email[MAX_EMAIL_LENGTH];
    int is_spam;
    pthread_mutex_t lock;
} Email;

Email emails[MAX_THREADS];

void *check_email(void *arg) {
    int i = *(int *) arg;
    char ch;
    int count = 0;

    pthread_mutex_lock(&emails[i].lock);
    while ((ch = emails[i].email[count])!= '\0') {
        if (ch == '@') {
            count++;
            continue;
        }
        if (ch == '.' && count > 2) {
            count++;
            continue;
        }
        if (ch == '.' && count == 2) {
            count++;
        } else {
            count++;
        }
    }
    if (count < 6 || strcmp(emails[i].email + count - 3, ".com")!= 0) {
        emails[i].is_spam = 1;
    }
    pthread_mutex_unlock(&emails[i].lock);
    return NULL;
}

int main() {
    int i;
    char input[MAX_EMAIL_LENGTH];

    for (i = 0; i < MAX_THREADS; i++) {
        pthread_mutex_init(&emails[i].lock, NULL);
    }

    while (1) {
        printf("Enter an email address (or type 'exit' to quit): ");
        fgets(input, MAX_EMAIL_LENGTH, stdin);

        if (strcmp(input, "exit") == 0) {
            break;
        }

        pthread_t threads[MAX_THREADS];
        int j = 0;

        for (i = 0; i < MAX_THREADS && j < MAX_THREADS; i++) {
            if (emails[i].is_spam == 0) {
                pthread_create(&threads[j], NULL, check_email, (void *)&i);
                j++;
            }
        }

        for (i = 0; i < j; i++) {
            pthread_join(threads[i], NULL);
        }
    }

    return 0;
}