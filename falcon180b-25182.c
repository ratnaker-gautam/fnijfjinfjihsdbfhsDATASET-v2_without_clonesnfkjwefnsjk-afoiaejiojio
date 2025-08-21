//Falcon-180B DATASET v1.0 Category: Mailing list manager ; Style: asynchronous
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

#define MAX_SUBSCRIBERS 100
#define MAX_EMAIL_LEN 100

typedef struct {
    char email[MAX_EMAIL_LEN];
    FILE *fp;
} Subscriber;

Subscriber subscribers[MAX_SUBSCRIBERS];
int num_subscribers = 0;

void *send_email_thread(void *arg) {
    char *subject = (char *)arg;
    int i;

    for (i = 0; i < num_subscribers; i++) {
        fprintf(subscribers[i].fp, "Subject: %s\n", subject);
        fprintf(subscribers[i].fp, "\n");
        fprintf(subscribers[i].fp, "Hello,\n");
        fprintf(subscribers[i].fp, "This is a test email.\n");
        fprintf(subscribers[i].fp, "Thank you.\n");
    }

    return NULL;
}

int add_subscriber(char *email) {
    int i;

    for (i = 0; i < num_subscribers; i++) {
        if (strcmp(subscribers[i].email, email) == 0) {
            return -1;
        }
    }

    if (num_subscribers >= MAX_SUBSCRIBERS) {
        return -1;
    }

    strcpy(subscribers[num_subscribers].email, email);
    subscribers[num_subscribers].fp = fopen(email, "a");

    if (subscribers[num_subscribers].fp == NULL) {
        return -1;
    }

    num_subscribers++;

    return 0;
}

int main() {
    pthread_t thread_id;
    char subject[MAX_EMAIL_LEN] = "Test Email";

    add_subscriber("test1@example.com");
    add_subscriber("test2@example.com");

    pthread_create(&thread_id, NULL, send_email_thread, (void *)subject);

    sleep(5);

    return 0;
}