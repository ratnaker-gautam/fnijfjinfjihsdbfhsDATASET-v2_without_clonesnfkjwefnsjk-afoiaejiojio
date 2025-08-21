//Falcon2-11B DATASET v1.0 Category: Mailing list manager ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct mailinglist {
    char name[50];
    int num_subscribers;
    char** subscribers;
};

struct mailinglist create_mailinglist(char* name, int num_subscribers) {
    struct mailinglist new_list;
    strcpy(new_list.name, name);
    new_list.num_subscribers = num_subscribers;
    new_list.subscribers = (char**) malloc(num_subscribers * sizeof(char*));
    return new_list;
}

void add_subscriber(struct mailinglist* list, char* subscriber) {
    list->subscribers[list->num_subscribers] = (char*) malloc(strlen(subscriber) + 1);
    strcpy(list->subscribers[list->num_subscribers], subscriber);
    list->num_subscribers++;
}

void remove_subscriber(struct mailinglist* list, char* subscriber) {
    for (int i = 0; i < list->num_subscribers; i++) {
        if (strcmp(list->subscribers[i], subscriber) == 0) {
            free(list->subscribers[i]);
            for (int j = i; j < list->num_subscribers - 1; j++) {
                list->subscribers[j] = list->subscribers[j + 1];
            }
            list->num_subscribers--;
            break;
        }
    }
}

void print_mailinglist(struct mailinglist* list) {
    printf("Mailing list name: %s\n", list->name);
    printf("Number of subscribers: %d\n", list->num_subscribers);
    printf("Subscribers:\n");
    for (int i = 0; i < list->num_subscribers; i++) {
        printf("- %s\n", list->subscribers[i]);
    }
}

int main() {
    struct mailinglist list = create_mailinglist("example_list", 5);
    add_subscriber(&list, "subscriber1");
    add_subscriber(&list, "subscriber2");
    add_subscriber(&list, "subscriber3");
    add_subscriber(&list, "subscriber4");
    add_subscriber(&list, "subscriber5");
    print_mailinglist(&list);

    remove_subscriber(&list, "subscriber2");
    print_mailinglist(&list);

    return 0;
}