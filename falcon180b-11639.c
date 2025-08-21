//Falcon-180B DATASET v1.0 Category: Mailing list manager ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_SUBJECTS 100
#define MAX_SUBJECT_LEN 100
#define MAX_RECIPIENTS 1000
#define MAX_RECIPIENT_LEN 100
#define MAX_MESSAGE_LEN 1000

typedef struct {
    char subject[MAX_SUBJECT_LEN];
    time_t timestamp;
    char recipients[MAX_RECIPIENTS][MAX_RECIPIENT_LEN];
    int recipient_count;
    char message[MAX_MESSAGE_LEN];
} message_t;

typedef struct {
    int count;
    message_t messages[MAX_SUBJECTS];
} mailing_list_t;

void init_mailing_list(mailing_list_t *list) {
    list->count = 0;
}

int add_message(mailing_list_t *list, const char *subject, const char *recipients, const char *message) {
    if (list->count >= MAX_SUBJECTS) {
        return -1;
    }

    message_t msg;
    strncpy(msg.subject, subject, MAX_SUBJECT_LEN - 1);
    msg.subject[MAX_SUBJECT_LEN - 1] = '\0';
    msg.timestamp = time(NULL);
    int recipient_count = 0;

    char *token = strtok(recipients, ",");
    while (token!= NULL && recipient_count < MAX_RECIPIENTS) {
        strncpy(msg.recipients[recipient_count], token, MAX_RECIPIENT_LEN - 1);
        msg.recipients[recipient_count][MAX_RECIPIENT_LEN - 1] = '\0';
        recipient_count++;
        msg.recipient_count = recipient_count;
        token = strtok(NULL, ",");
    }

    strncpy(msg.message, message, MAX_MESSAGE_LEN - 1);
    msg.message[MAX_MESSAGE_LEN - 1] = '\0';

    list->messages[list->count++] = msg;

    return 0;
}

int send_messages(mailing_list_t *list) {
    for (int i = 0; i < list->count; i++) {
        message_t msg = list->messages[i];

        printf("Sending message with subject '%s' to %d recipients:\n", msg.subject, msg.recipient_count);

        for (int j = 0; j < msg.recipient_count; j++) {
            printf("  %s\n", msg.recipients[j]);
        }

        printf("  Message: %s\n\n", msg.message);
    }

    return 0;
}

int main() {
    mailing_list_t list;
    init_mailing_list(&list);

    add_message(&list, "Test Message 1", "recipient1@example.com,recipient2@example.com", "This is a test message.");
    add_message(&list, "Test Message 2", "recipient3@example.com", "Another test message.");

    send_messages(&list);

    return 0;
}