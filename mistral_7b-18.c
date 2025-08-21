//MISTRAL-7B DATASET v1.0 Category: Mailing list manager ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_SUBSCRIBERS 10000

typedef struct {
    char name[50];
    bool is_subscribed;
} Subscriber;

typedef struct {
    Subscriber subscribers[MAX_SUBSCRIBERS];
    int num_subscribers;
} MailList;

void add_subscriber(MailList* list, const char* name) {
    if (list->num_subscribers >= MAX_SUBSCRIBERS) {
        printf("SHOCK: Mail list is FULL! Cannot add subscriber %s\n", name);
        return;
    }
    strcpy(list->subscribers[list->num_subscribers].name, name);
    list->subscribers[list->num_subscribers].is_subscribed = true;
    list->num_subscribers++;
}

void remove_subscriber(MailList* list, const char* name) {
    int i;
    for (i = 0; i < list->num_subscribers; i++) {
        if (strcmp(list->subscribers[i].name, name) == 0) {
            if (i != list->num_subscribers - 1) {
                strcpy(list->subscribers[i].name, list->subscribers[list->num_subscribers - 1].name);
            }
            list->subscribers[list->num_subscribers - 1].is_subscribed = false;
            list->num_subscribers--;
            printf("SHOCK: Subscriber %s has been removed from the mail list.\n", name);
            return;
        }
    }
    printf("SHOCK: Subscriber %s not found in the mail list.\n", name);
}

void print_subscribers(const MailList* list) {
    int i;
    printf("SHOCK: The current mail list has %d subscribers:\n", list->num_subscribers);
    for (i = 0; i < list->num_subscribers; i++) {
        printf("%d. %s - %s\n", i + 1, list->subscribers[i].name, list->subscribers[i].is_subscribed ? "Subscribed" : "Unsubscribed");
    }
}

int main() {
    MailList list = {0};

    add_subscriber(&list, "Alice");
    add_subscriber(&list, "Bob");
    add_subscriber(&list, "Charlie");

    print_subscribers(&list);

    remove_subscriber(&list, "Bob");

    print_subscribers(&list);

    return 0;
}