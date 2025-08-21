//Falcon-180B DATASET v1.0 Category: Email Client ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <time.h>

#define MAX_EMAILS 10
#define MAX_THREADS 5

typedef struct email {
    char from[50];
    char to[50];
    char subject[100];
    char body[500];
} Email;

Email emails[MAX_EMAILS];
int num_emails = 0;

void add_email(Email* email) {
    if (num_emails >= MAX_EMAILS) {
        printf("Error: Max emails reached\n");
        return;
    }
    memcpy(&emails[num_emails], email, sizeof(Email));
    num_emails++;
}

void* send_email_thread(void* arg) {
    Email* email = (Email*) arg;
    printf("Sending email from %s to %s with subject %s\n", email->from, email->to, email->subject);
}

int main() {
    srand(time(NULL));
    for (int i = 0; i < MAX_EMAILS; i++) {
        Email email;
        strcpy(email.from, "sender@example.com");
        strcpy(email.to, "recipient@example.com");
        sprintf(email.subject, "Subject %d", i);
        sprintf(email.body, "Body %d", i);
        add_email(&email);
    }

    for (int i = 0; i < num_emails; i++) {
        pthread_t thread_id;
        pthread_create(&thread_id, NULL, send_email_thread, &emails[i]);
    }

    for (int i = 0; i < num_emails; i++) {
        pthread_join(NULL, NULL);
    }

    return 0;
}