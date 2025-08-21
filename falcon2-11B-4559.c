//Falcon2-11B DATASET v1.0 Category: Mailing list manager ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LIST_SIZE 100
#define MAX_EMAIL_SIZE 50

struct list_item {
    char name[MAX_EMAIL_SIZE];
    struct list_item *next;
};

struct list_item *head = NULL;

void add_to_list(char *email) {
    struct list_item *new_item = malloc(sizeof(struct list_item));
    if (new_item == NULL) {
        printf("Memory allocation failed.\n");
        return;
    }
    strncpy(new_item->name, email, MAX_EMAIL_SIZE);
    new_item->next = NULL;
    if (head == NULL) {
        head = new_item;
    } else {
        struct list_item *current = head;
        while (current->next!= NULL) {
            current = current->next;
        }
        current->next = new_item;
    }
}

void remove_from_list(char *email) {
    struct list_item *current = head;
    while (current!= NULL) {
        if (strcmp(current->name, email) == 0) {
            if (current == head) {
                head = current->next;
                free(current);
                return;
            } else {
                struct list_item *prev = current;
                while (current->next!= NULL) {
                    prev = current;
                    current = current->next;
                }
                prev->next = current->next;
                free(current);
                return;
            }
        } else {
            current = current->next;
        }
    }
    printf("Email not found in the list.\n");
}

void display_list() {
    struct list_item *current = head;
    while (current!= NULL) {
        printf("%s\n", current->name);
        current = current->next;
    }
}

int main() {
    char email1[] = "user1@example.com";
    char email2[] = "user2@example.com";
    char email3[] = "user3@example.com";

    add_to_list(email1);
    add_to_list(email2);
    add_to_list(email3);

    display_list();

    remove_from_list(email1);

    display_list();

    return 0;
}