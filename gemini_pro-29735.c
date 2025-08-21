//GEMINI-pro DATASET v1.0 Category: Mailing list manager ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct mailing_list {
    char name[50];
    char email[50];
};

void add_subscriber(struct mailing_list *list, int *num_subscribers, char *name, char *email) {
    strcpy(list[*num_subscribers].name, name);
    strcpy(list[*num_subscribers].email, email);
    *num_subscribers = *num_subscribers + 1;
}

void remove_subscriber(struct mailing_list *list, int *num_subscribers, char *name) {
    int i;
    for (i = 0; i < *num_subscribers; i++) {
        if (strcmp(list[i].name, name) == 0) {
            break;
        }
    }

    if (i < *num_subscribers) {
        for (i = i; i < *num_subscribers - 1; i++) {
            strcpy(list[i].name, list[i + 1].name);
            strcpy(list[i].email, list[i + 1].email);
        }
        *num_subscribers = *num_subscribers - 1;
    }
}

void send_email(struct mailing_list *list, int num_subscribers, char *subject, char *body) {
    int i;
    for (i = 0; i < num_subscribers; i++) {
        printf("To: %s <%s>\n", list[i].name, list[i].email);
        printf("Subject: %s\n", subject);
        printf("Body: %s\n\n", body);
    }
}

int main() {
    struct mailing_list list[100];
    int num_subscribers = 0;

    add_subscriber(list, &num_subscribers, "John Doe", "john.doe@example.com");
    add_subscriber(list, &num_subscribers, "Jane Doe", "jane.doe@example.com");
    add_subscriber(list, &num_subscribers, "Bob Smith", "bob.smith@example.com");
    add_subscriber(list, &num_subscribers, "Alice Johnson", "alice.johnson@example.com");

    send_email(list, num_subscribers, "Welcome to the mailing list", "This is a test email from the mailing list manager program.");

    remove_subscriber(list, &num_subscribers, "Bob Smith");

    send_email(list, num_subscribers, "Bob has been removed from the mailing list", "This is a test email to confirm that Bob Smith has been removed from the mailing list.");

    return 0;
}