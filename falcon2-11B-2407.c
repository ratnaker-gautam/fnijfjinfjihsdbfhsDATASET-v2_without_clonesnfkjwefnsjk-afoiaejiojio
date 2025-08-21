//Falcon2-11B DATASET v1.0 Category: Mailing list manager ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_EMAILS 10

typedef struct {
    char email[50];
    struct User *next;
} User;

typedef struct {
    User *head;
    User *tail;
} MailingList;

void add_user(MailingList *ml, char *email) {
    User *new_user = malloc(sizeof(User));
    if (new_user == NULL) {
        printf("Out of memory!\n");
        return;
    }

    strcpy(new_user->email, email);

    if (ml->head == NULL) {
        ml->head = new_user;
        ml->tail = new_user;
    } else {
        ml->tail->next = new_user;
        ml->tail = new_user;
    }
}

void remove_user(MailingList *ml, char *email) {
    User *current = ml->head;
    User *prev = NULL;

    while (current!= NULL && strcmp(current->email, email)!= 0) {
        prev = current;
        current = current->next;
    }

    if (current!= NULL && strcmp(current->email, email) == 0) {
        if (prev == NULL) {
            ml->head = current->next;
        } else {
            prev->next = current->next;
        }

        free(current);
    }
}

void list_users(MailingList *ml) {
    User *current = ml->head;

    while (current!= NULL) {
        printf("%s\n", current->email);
        current = current->next;
    }
}

int main() {
    MailingList ml;
    ml.head = NULL;
    ml.tail = NULL;

    add_user(&ml, "john@example.com");
    add_user(&ml, "jane@example.com");
    add_user(&ml, "jim@example.com");

    list_users(&ml);
    remove_user(&ml, "jane@example.com");
    list_users(&ml);

    return 0;
}