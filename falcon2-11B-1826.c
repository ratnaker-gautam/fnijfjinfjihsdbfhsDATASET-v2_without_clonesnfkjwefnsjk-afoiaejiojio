//Falcon2-11B DATASET v1.0 Category: Mailing list manager ; Style: Cyberpunk
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define MAILING_LIST_SIZE 100
#define MAX_SUBJECT_LENGTH 80
#define MAX_BODY_LENGTH 1000

typedef struct {
    char name[100];
    char email[100];
    char subject[MAX_SUBJECT_LENGTH];
    char body[MAX_BODY_LENGTH];
} MailingListEntry;

typedef struct {
    MailingListEntry entries[MAILING_LIST_SIZE];
    int count;
} MailingList;

void initMailingList(MailingList* list) {
    list->count = 0;
    memset(list->entries, 0, sizeof(list->entries));
}

void addEntryToMailingList(MailingList* list, const char* name, const char* email, const char* subject, const char* body) {
    if (list->count < MAILING_LIST_SIZE) {
        strncpy(list->entries[list->count].name, name, 100);
        strncpy(list->entries[list->count].email, email, 100);
        strncpy(list->entries[list->count].subject, subject, MAX_SUBJECT_LENGTH);
        strncpy(list->entries[list->count].body, body, MAX_BODY_LENGTH);
        list->count++;
    }
}

void printMailingList(MailingList* list) {
    for (int i = 0; i < list->count; i++) {
        printf("%s %s - %s\n", list->entries[i].name, list->entries[i].email, list->entries[i].subject);
    }
}

void deleteMailingList(MailingList* list) {
    memset(list->entries, 0, sizeof(list->entries));
    list->count = 0;
}

int main() {
    srand(time(NULL)); // Seed the random number generator

    MailingList mailingList;
    initMailingList(&mailingList);

    addEntryToMailingList(&mailingList, "John Doe", "john@example.com", "Subject 1", "Body 1");
    addEntryToMailingList(&mailingList, "Jane Smith", "jane@example.com", "Subject 2", "Body 2");
    addEntryToMailingList(&mailingList, "Bob Johnson", "bob@example.com", "Subject 3", "Body 3");

    printMailingList(&mailingList);

    deleteMailingList(&mailingList);

    return 0;
}