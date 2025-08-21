//MISTRAL-7B DATASET v1.0 Category: Mailing list manager ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define MAX_LIST_SIZE 100
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    char email[100];
} Subscriber;

typedef struct {
    Subscriber subs[MAX_LIST_SIZE];
    int count;
} MailList;

void add_subscriber(MailList *list, const char *name, const char *email) {
    if (list->count >= MAX_LIST_SIZE) {
        fprintf(stderr, "Mail list is full.\n");
        return;
    }
    strcpy(list->subs[list->count].name, name);
    strcpy(list->subs[list->count].email, email);
    list->count++;
}

void remove_subscriber(MailList *list, const char *name) {
    int i;
    for (i = 0; i < list->count; i++) {
        if (strcmp(list->subs[i].name, name) == 0) {
            memmove(&list->subs[i], &list->subs[i+1],
                    (list->count - i - 1) * sizeof(Subscriber));
            list->count--;
            break;
        }
    }
}

void print_list(const MailList *list) {
    int i;
    for (i = 0; i < list->count; i++) {
        printf("%s <%s>\n", list->subs[i].name, list->subs[i].email);
    }
}

int main() {
    MailList list;
    list.count = 0;

    add_subscriber(&list, "Alice", "alice@example.com");
    add_subscriber(&list, "Bob", "bob@example.com");
    add_subscriber(&list, "Charlie", "charlie@example.com");

    print_list(&list);

    remove_subscriber(&list, "Bob");

    print_list(&list);

    return 0;
}