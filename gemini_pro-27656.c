//GEMINI-pro DATASET v1.0 Category: Mailing list manager ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LENGTH 50
#define MAX_EMAIL_LENGTH 50
#define MAX_LIST_SIZE 100

typedef struct {
    char name[MAX_NAME_LENGTH];
    char email[MAX_EMAIL_LENGTH];
} subscriber;

typedef struct {
    subscriber subscribers[MAX_LIST_SIZE];
    int num_subscribers;
} mailing_list;

mailing_list create_mailing_list() {
    mailing_list list;
    list.num_subscribers = 0;
    return list;
}

void add_subscriber(mailing_list *list, const char *name, const char *email) {
    if (list->num_subscribers < MAX_LIST_SIZE) {
        strcpy(list->subscribers[list->num_subscribers].name, name);
        strcpy(list->subscribers[list->num_subscribers].email, email);
        list->num_subscribers++;
    } else {
        printf("Error: Mailing list is full.\n");
    }
}

void remove_subscriber(mailing_list *list, const char *name) {
    int i;
    for (i = 0; i < list->num_subscribers; i++) {
        if (strcmp(list->subscribers[i].name, name) == 0) {
            list->num_subscribers--;
            for (; i < list->num_subscribers; i++) {
                list->subscribers[i] = list->subscribers[i + 1];
            }
            break;
        }
    }
}

void send_email(mailing_list *list, const char *subject, const char *body) {
    int i;
    for (i = 0; i < list->num_subscribers; i++) {
        printf("To: %s <%s>\n", list->subscribers[i].name, list->subscribers[i].email);
        printf("Subject: %s\n", subject);
        printf("Body: %s\n\n", body);
    }
}

int main() {
    mailing_list list = create_mailing_list();
    add_subscriber(&list, "John Doe", "john.doe@example.com");
    add_subscriber(&list, "Jane Smith", "jane.smith@example.com");
    send_email(&list, "Thank you for subscribing!", "We are grateful for your support!");
    remove_subscriber(&list, "John Doe");
    send_email(&list, "We're sorry to see you go!", "We hope you'll come back soon!");
    return 0;
}