//Falcon-180B DATASET v1.0 Category: Mailing list manager ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME 50
#define MAX_EMAIL 100

struct mailing_list {
    char name[MAX_NAME];
    char email[MAX_EMAIL];
    int subscribed;
};

void add_subscriber(struct mailing_list *list, int num_subscribers, char *name, char *email) {
    if (num_subscribers >= 100) {
        printf("Sorry, the mailing list is full.\n");
        return;
    }
    strcpy(list[num_subscribers].name, name);
    strcpy(list[num_subscribers].email, email);
    list[num_subscribers].subscribed = 1;
    num_subscribers++;
}

void remove_subscriber(struct mailing_list *list, int num_subscribers, char *email) {
    int i;
    for (i = 0; i < num_subscribers; i++) {
        if (strcmp(list[i].email, email) == 0) {
            list[i].subscribed = 0;
            printf("Subscriber removed from mailing list.\n");
            return;
        }
    }
    printf("Subscriber not found on mailing list.\n");
}

void send_email(struct mailing_list *list, int num_subscribers, char *subject, char *message) {
    int i;
    for (i = 0; i < num_subscribers; i++) {
        if (list[i].subscribed == 1) {
            printf("Sending email to %s (%s)...\n", list[i].name, list[i].email);
        }
    }
}

int main() {
    struct mailing_list list[100];
    int num_subscribers = 0;

    add_subscriber(list, num_subscribers, "John Doe", "john.doe@example.com");
    add_subscriber(list, num_subscribers, "Jane Doe", "jane.doe@example.com");

    send_email(list, num_subscribers, "Test Email", "This is a test email from the mailing list manager.");

    remove_subscriber(list, num_subscribers, "john.doe@example.com");

    send_email(list, num_subscribers, "Another Test Email", "This is another test email from the mailing list manager.");

    return 0;
}