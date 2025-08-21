//Falcon-180B DATASET v1.0 Category: Mailing list manager ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LEN 64
#define MAX_EMAIL_LEN 128
#define MAX_SUBJECT_LEN 256
#define MAX_MESSAGE_LEN 1024

typedef struct {
    char name[MAX_NAME_LEN];
    char email[MAX_EMAIL_LEN];
} Subscriber;

typedef struct {
    char subject[MAX_SUBJECT_LEN];
    char message[MAX_MESSAGE_LEN];
    Subscriber *subscribers;
    int num_subscribers;
} MailingList;

void add_subscriber(MailingList *list, Subscriber *subscriber) {
    list->subscribers = realloc(list->subscribers, sizeof(Subscriber) * (list->num_subscribers + 1));
    memcpy(&list->subscribers[list->num_subscribers], subscriber, sizeof(Subscriber));
    list->num_subscribers++;
}

int main() {
    MailingList list;
    list.num_subscribers = 0;

    char input[MAX_SUBJECT_LEN + MAX_MESSAGE_LEN];
    while (fgets(input, sizeof(input), stdin)!= NULL) {
        char *subject = strtok(input, "\n");
        char *message = strtok(NULL, "\n");

        if (subject == NULL || message == NULL) {
            printf("Invalid input\n");
            continue;
        }

        Subscriber subscriber;
        strncpy(subscriber.name, "John Doe", MAX_NAME_LEN);
        strncpy(subscriber.email, "johndoe@example.com", MAX_EMAIL_LEN);
        add_subscriber(&list, &subscriber);

        printf("Sending email to %s (%s)\n", subscriber.name, subscriber.email);
        printf("Subject: %s\n", subject);
        printf("Message:\n%s\n", message);
    }

    return 0;
}