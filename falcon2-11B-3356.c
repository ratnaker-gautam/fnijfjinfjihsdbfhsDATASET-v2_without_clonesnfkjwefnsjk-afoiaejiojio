//Falcon2-11B DATASET v1.0 Category: Mailing list manager ; Style: realistic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_NAME_LENGTH 100

struct mailing_list {
    char name[MAX_NAME_LENGTH];
    struct mailing_list* next;
};

struct mailing_list* add_to_list(struct mailing_list** head_ref, const char* name) {
    struct mailing_list* new_node = (struct mailing_list*) malloc(sizeof(struct mailing_list));
    if (new_node == NULL) {
        fprintf(stderr, "Failed to allocate memory\n");
        return NULL;
    }

    strncpy(new_node->name, name, MAX_NAME_LENGTH);
    new_node->next = NULL;

    if (*head_ref == NULL) {
        *head_ref = new_node;
    } else {
        struct mailing_list* current = *head_ref;
        while (current->next!= NULL) {
            current = current->next;
        }
        current->next = new_node;
    }

    return new_node;
}

void remove_from_list(struct mailing_list** head_ref, const char* name) {
    struct mailing_list* current = *head_ref;
    struct mailing_list* prev = NULL;

    while (current!= NULL) {
        if (strcmp(current->name, name) == 0) {
            if (prev!= NULL) {
                prev->next = current->next;
            } else {
                *head_ref = current->next;
            }
            free(current);
            return;
        }
        prev = current;
        current = current->next;
    }
}

void print_list(struct mailing_list* head) {
    struct mailing_list* current = head;

    while (current!= NULL) {
        printf("%s\n", current->name);
        current = current->next;
    }
}

int main() {
    struct mailing_list* head = NULL;
    add_to_list(&head, "Alice");
    add_to_list(&head, "Bob");
    add_to_list(&head, "Charlie");
    add_to_list(&head, "David");

    print_list(head);
    remove_from_list(&head, "Alice");
    print_list(head);

    return 0;
}