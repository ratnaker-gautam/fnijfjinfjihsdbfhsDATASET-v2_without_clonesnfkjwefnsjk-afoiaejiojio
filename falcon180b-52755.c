//Falcon-180B DATASET v1.0 Category: Mailing list manager ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LEN 100
#define MAX_EMAIL_LEN 100

struct subscriber {
    char name[MAX_NAME_LEN];
    char email[MAX_EMAIL_LEN];
};

void add_subscriber(struct subscriber *subscribers, int num_subscribers, char *name, char *email) {
    for (int i = 0; i < num_subscribers; i++) {
        if (strcmp(email, subscribers[i].email) == 0) {
            printf("Subscriber already exists.\n");
            return;
        }
    }

    strcpy(subscribers[num_subscribers].name, name);
    strcpy(subscribers[num_subscribers].email, email);
    num_subscribers++;
}

void delete_subscriber(struct subscriber *subscribers, int num_subscribers, char *email) {
    for (int i = 0; i < num_subscribers; i++) {
        if (strcmp(email, subscribers[i].email) == 0) {
            for (int j = i; j < num_subscribers - 1; j++) {
                strcpy(subscribers[j].name, subscribers[j+1].name);
                strcpy(subscribers[j].email, subscribers[j+1].email);
            }
            num_subscribers--;
            break;
        }
    }
}

void print_subscribers(struct subscriber *subscribers, int num_subscribers) {
    printf("Name\tEmail\n");
    for (int i = 0; i < num_subscribers; i++) {
        printf("%s\t%s\n", subscribers[i].name, subscribers[i].email);
    }
}

void send_email(struct subscriber *subscribers, int num_subscribers, char *subject, char *message) {
    for (int i = 0; i < num_subscribers; i++) {
        printf("Sending email to %s (%s)\n", subscribers[i].name, subscribers[i].email);
    }
}

int main() {
    struct subscriber subscribers[100];
    int num_subscribers = 0;

    add_subscriber(subscribers, num_subscribers, "John Doe", "johndoe@example.com");
    add_subscriber(subscribers, num_subscribers, "Jane Smith", "janesmith@example.com");

    print_subscribers(subscribers, num_subscribers);

    delete_subscriber(subscribers, num_subscribers, "janesmith@example.com");

    print_subscribers(subscribers, num_subscribers);

    send_email(subscribers, num_subscribers, "Test Email", "This is a test email.");

    return 0;
}