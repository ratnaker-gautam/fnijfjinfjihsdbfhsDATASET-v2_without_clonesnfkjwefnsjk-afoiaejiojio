//MISTRAL-7B DATASET v1.0 Category: Mailing list manager ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

typedef struct Subscriber {
    char name[50];
    char email[100];
    struct Subscriber *next;
} Subscriber;

typedef struct MailingList {
    char name[50];
    Subscriber *head;
    int num_subscribers;
} MailingList;

void add_subscriber(MailingList *list, char *name, char *email) {
    Subscriber *new_subscriber = (Subscriber *)malloc(sizeof(Subscriber));
    strcpy(new_subscriber->name, name);
    strcpy(new_subscriber->email, email);
    new_subscriber->next = list->head;
    list->head = new_subscriber;
    list->num_subscribers++;
}

void remove_subscriber(MailingList *list, char *email) {
    Subscriber *current = list->head;
    Subscriber *previous = NULL;

    while (current != NULL) {
        if (strcmp(current->email, email) == 0) {
            if (previous == NULL) {
                list->head = current->next;
            } else {
                previous->next = current->next;
            }
            free(current);
            list->num_subscribers--;
            break;
        }
        previous = current;
        current = current->next;
    }
}

void print_mailing_list(MailingList *list) {
    Subscriber *current = list->head;

    printf("Mailing List: %s\n", list->name);
    printf("Subscribers:\n");

    while (current != NULL) {
        printf("%s <%s>\n", current->name, current->email);
        current = current->next;
    }
}

int main() {
    MailingList list;
    strcpy(list.name, "Example Mailing List");
    list.head = NULL;
    list.num_subscribers = 0;

    add_subscriber(&list, "John Doe", "john.doe@example.com");
    add_subscriber(&list, "Jane Doe", "jane.doe@example.com");
    add_subscriber(&list, "Bob Smith", "bob.smith@example.com");

    print_mailing_list(&list);

    remove_subscriber(&list, "bob.smith@example.com");

    print_mailing_list(&list);

    free(list.head);

    return 0;
}