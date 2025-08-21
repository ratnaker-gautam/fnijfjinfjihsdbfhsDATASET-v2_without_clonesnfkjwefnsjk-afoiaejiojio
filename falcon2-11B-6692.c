//Falcon2-11B DATASET v1.0 Category: Mailing list manager ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_EMAIL 100

struct Email {
    char email[MAX_EMAIL];
    struct Email* next;
};

struct MailingList {
    struct Email* head;
};

struct Email* createEmail(const char* email) {
    struct Email* newEmail = (struct Email*)malloc(sizeof(struct Email));
    if (newEmail == NULL) {
        perror("Error allocating memory");
        exit(1);
    }
    strcpy(newEmail->email, email);
    newEmail->next = NULL;
    return newEmail;
}

void printList(struct MailingList* list) {
    struct Email* current = list->head;
    while (current!= NULL) {
        printf("%s\n", current->email);
        current = current->next;
    }
}

void addEmailToList(struct MailingList* list, const char* email) {
    struct Email* newEmail = createEmail(email);
    if (list->head == NULL) {
        list->head = newEmail;
    } else {
        struct Email* current = list->head;
        while (current->next!= NULL) {
            current = current->next;
        }
        current->next = newEmail;
    }
}

void removeEmailFromList(struct MailingList* list, const char* email) {
    struct Email* current = list->head;
    while (current!= NULL) {
        if (strcmp(current->email, email) == 0) {
            if (current->next == NULL) {
                free(current);
                list->head = NULL;
            } else {
                struct Email* temp = current->next;
                free(current);
                list->head = temp;
            }
            return;
        }
        current = current->next;
    }
    printf("Email not found in the mailing list\n");
}

int main() {
    struct MailingList mailingList;
    mailingList.head = NULL;

    addEmailToList(&mailingList, "user1@example.com");
    addEmailToList(&mailingList, "user2@example.com");
    addEmailToList(&mailingList, "user3@example.com");

    printList(&mailingList);

    removeEmailFromList(&mailingList, "user1@example.com");

    printList(&mailingList);

    return 0;
}