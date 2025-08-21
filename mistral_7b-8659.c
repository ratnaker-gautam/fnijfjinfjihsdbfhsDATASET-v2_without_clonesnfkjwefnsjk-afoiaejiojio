//MISTRAL-7B DATASET v1.0 Category: Mailing list manager ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#define MAX_LIST_SIZE 100
#define MAX_EMAIL_LEN 50

// Circular buffer structure
typedef struct {
    int head;
    int tail;
    int count;
    char emails[MAX_LIST_SIZE][MAX_EMAIL_LEN];
} CircularBuffer;

// Initialize circular buffer
CircularBuffer initBuffer() {
    CircularBuffer cb;
    cb.head = 0;
    cb.tail = 0;
    cb.count = 0;
    return cb;
}

// Add email to circular buffer
void addEmail(CircularBuffer *cb, char *email) {
    if (cb->count == MAX_LIST_SIZE) {
        printf("Mailing list is full. Cannot add email %s.\n", email);
        return;
    }

    strcpy(cb->emails[cb->tail], email);
    cb->tail = (cb->tail + 1) % MAX_LIST_SIZE;
    cb->count++;
}

// Remove email from circular buffer
void removeEmail(CircularBuffer *cb, int index) {
    if (cb->count == 0) {
        printf("Mailing list is empty.\n");
        return;
    }

    if (index < 0 || index >= cb->count) {
        printf("Invalid index %d.\n", index);
        return;
    }

    int pos = cb->head + index;
    strcpy(cb->emails[pos], "");

    cb->count--;
    if (cb->count == 0) {
        cb->head = cb->tail = 0;
    } else {
        cb->head = (cb->head + 1) % MAX_LIST_SIZE;
    }
}

// Display all emails in circular buffer
void displayEmails(CircularBuffer cb) {
    if (cb.count == 0) {
        printf("Mailing list is empty.\n");
        return;
    }

    int i;
    for (i = cb.head; i < cb.head + cb.count; i = (i + 1) % MAX_LIST_SIZE) {
        printf("%s\n", cb.emails[i]);
    }
}

// Mailing list manager structure
typedef struct {
    CircularBuffer subscribers;
    CircularBuffer unsubscribers;
} MailingListManager;

// Initialize mailing list manager
MailingListManager initMailingListManager() {
    MailingListManager mlm;
    mlm.subscribers = initBuffer();
    mlm.unsubscribers = initBuffer();
    return mlm;
}

int main() {
    MailingListManager mlm = initMailingListManager();

    addEmail(&mlm.subscribers, "user1@example.com");
    addEmail(&mlm.subscribers, "user2@example.com");
    addEmail(&mlm.subscribers, "user3@example.com");

    printf("Subscribers:\n");
    displayEmails(mlm.subscribers);

    addEmail(&mlm.unsubscribers, "user1@example.com");

    printf("Unsubscribers:\n");
    displayEmails(mlm.unsubscribers);

    removeEmail(&mlm.subscribers, 1);

    printf("Subscribers after removing user2@example.com:\n");
    displayEmails(mlm.subscribers);

    return 0;
}