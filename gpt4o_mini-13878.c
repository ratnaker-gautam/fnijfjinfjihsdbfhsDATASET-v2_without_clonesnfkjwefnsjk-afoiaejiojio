//GPT-4o-mini DATASET v1.0 Category: Email Client ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>

#define MAX_EMAILS 50
#define EMAIL_LENGTH 256
#define NAME_LENGTH 50
#define BUFFER_SIZE 1024

typedef struct {
    char sender[NAME_LENGTH];
    char recipient[NAME_LENGTH];
    char subject[EMAIL_LENGTH];
    char body[BUFFER_SIZE];
    int id;
    int read;
} Email;

Email emailDatabase[MAX_EMAILS];
int emailCount = 0;
pthread_mutex_t emailMutex;

void initEmailDatabase() {
    pthread_mutex_lock(&emailMutex);
    emailCount = 0; // Resets the email count
    pthread_mutex_unlock(&emailMutex);
}

void sendEmail(const char *sender, const char *recipient, const char *subject, const char *body) {
    pthread_mutex_lock(&emailMutex);
    if (emailCount < MAX_EMAILS) {
        Email *email = &emailDatabase[emailCount];
        strncpy(email->sender, sender, NAME_LENGTH);
        strncpy(email->recipient, recipient, NAME_LENGTH);
        strncpy(email->subject, subject, EMAIL_LENGTH);
        strncpy(email->body, body, BUFFER_SIZE);
        email->id = emailCount;
        email->read = 0;
        emailCount++;
        printf("Email sent from %s to %s.\n", sender, recipient);
    } else {
        printf("Email database is full. Unable to send email.\n");
    }
    pthread_mutex_unlock(&emailMutex);
}

void readEmail(int id) {
    pthread_mutex_lock(&emailMutex);
    if (id < emailCount && id >= 0) {
        Email *email = &emailDatabase[id];
        if (!email->read) {
            printf("From: %s\n", email->sender);
            printf("To: %s\n", email->recipient);
            printf("Subject: %s\n", email->subject);
            printf("Body:\n%s\n", email->body);
            email->read = 1; // Mark as read
        } else {
            printf("Email ID %d has already been read.\n", id);
        }
    } else {
        printf("Invalid email ID: %d.\n", id);
    }
    pthread_mutex_unlock(&emailMutex);
}

void listEmails() {
    pthread_mutex_lock(&emailMutex);
    printf("Listing Emails:\n");
    for (int i = 0; i < emailCount; i++) {
        printf("ID: %d | From: %s | Subject: %s | Status: %s\n",
            emailDatabase[i].id,
            emailDatabase[i].sender,
            emailDatabase[i].subject,
            emailDatabase[i].read ? "Read" : "Unread");
    }
    pthread_mutex_unlock(&emailMutex);
}

void *emailSender(void *arg) {
    char *testBody = "Greetings from the future! This is an example email.";
    sendEmail("future@sciencefiction.com", "user@domain.com", "Hello from the Future", testBody);
    return NULL;
}

void *emailFetcher(void *arg) {
    for (int i = 0; i < emailCount; i++) {
        readEmail(i);
        sleep(1); // Pause between reading emails
    }
    return NULL;
}

int main() {
    pthread_mutex_init(&emailMutex, NULL);
    initEmailDatabase();

    pthread_t senderThread, fetcherThread;

    pthread_create(&senderThread, NULL, emailSender, NULL);
    sleep(1); // Ensure email is sent before fetching
    pthread_create(&fetcherThread, NULL, emailFetcher, NULL);

    pthread_join(senderThread, NULL);
    pthread_join(fetcherThread, NULL);

    listEmails();

    pthread_mutex_destroy(&emailMutex);
    return 0;
}