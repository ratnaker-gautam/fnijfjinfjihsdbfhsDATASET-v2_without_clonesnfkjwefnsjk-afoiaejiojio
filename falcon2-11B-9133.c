//Falcon2-11B DATASET v1.0 Category: Mailing list manager ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct subscriber {
    char name[100];
    char email[100];
} Subscriber;

typedef struct mailing_list {
    Subscriber subscribers[100];
    int num_subscribers;
} MailingList;

void add_subscriber(MailingList *list, const char *name, const char *email) {
    int i;
    Subscriber new_subscriber;

    for (i = 0; i < list->num_subscribers; i++) {
        if (strcmp(list->subscribers[i].name, name) == 0) {
            printf("Subscriber '%s' already exists in the mailing list.\n", name);
            return;
        }
    }

    strcpy(new_subscriber.name, name);
    strcpy(new_subscriber.email, email);
    list->subscribers[list->num_subscribers] = new_subscriber;
    list->num_subscribers++;

    printf("Subscriber '%s' added to the mailing list.\n", name);
}

void remove_subscriber(MailingList *list, const char *name) {
    int i;

    for (i = 0; i < list->num_subscribers; i++) {
        if (strcmp(list->subscribers[i].name, name) == 0) {
            printf("Subscriber '%s' removed from the mailing list.\n", name);
            for (int j = i; j < list->num_subscribers - 1; j++) {
                list->subscribers[j] = list->subscribers[j + 1];
            }
            list->num_subscribers--;
            return;
        }
    }

    printf("Subscriber '%s' not found in the mailing list.\n", name);
}

void display_list(const MailingList *list) {
    int i;

    printf("Mailing List:\n");
    for (i = 0; i < list->num_subscribers; i++) {
        printf("%s (%s)\n", list->subscribers[i].name, list->subscribers[i].email);
    }
}

void update_subscriber(MailingList *list, const char *name, const char *new_email) {
    int i;

    for (i = 0; i < list->num_subscribers; i++) {
        if (strcmp(list->subscribers[i].name, name) == 0) {
            strcpy(list->subscribers[i].email, new_email);
            printf("Subscriber '%s' email updated to '%s'.\n", name, new_email);
            return;
        }
    }

    printf("Subscriber '%s' not found in the mailing list.\n", name);
}

int check_subscriber(const MailingList *list, const char *name) {
    int i;

    for (i = 0; i < list->num_subscribers; i++) {
        if (strcmp(list->subscribers[i].name, name) == 0) {
            return 1;
        }
    }

    return 0;
}

int search_subscriber(const MailingList *list, const char *name) {
    int i;

    for (i = 0; i < list->num_subscribers; i++) {
        if (strcmp(list->subscribers[i].name, name) == 0) {
            return 1;
        }
    }

    return 0;
}

int main() {
    MailingList list;
    list.num_subscribers = 0;

    add_subscriber(&list, "John Doe", "john@example.com");
    add_subscriber(&list, "Jane Doe", "jane@example.com");
    add_subscriber(&list, "Jim Smith", "jim@example.com");

    remove_subscriber(&list, "Jane Doe");
    remove_subscriber(&list, "Jim Smith");

    display_list(&list);
    update_subscriber(&list, "John Doe", "john.doe@example.com");
    check_subscriber(&list, "Jane Doe");
    check_subscriber(&list, "Jim Smith");
    search_subscriber(&list, "Jane Doe");
    search_subscriber(&list, "Jim Smith");

    return 0;
}