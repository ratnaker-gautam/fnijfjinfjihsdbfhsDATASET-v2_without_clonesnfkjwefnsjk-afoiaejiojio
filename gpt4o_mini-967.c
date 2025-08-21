//GPT-4o-mini DATASET v1.0 Category: Mailing list manager ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LISTS 10
#define MAX_EMAILS 100
#define MAX_LENGTH 256

typedef struct {
    char emails[MAX_EMAILS][MAX_LENGTH];
    int count;
} MailingList;

typedef struct {
    MailingList lists[MAX_LISTS];
    int totalLists;
} MailingListManager;

// Function to initialize the mailing list manager
void initMailingListManager(MailingListManager *manager) {
    manager->totalLists = 0;
    for (int i = 0; i < MAX_LISTS; i++) {
        manager->lists[i].count = 0;
    }
}

// Function to add a new mailing list
void addMailingList(MailingListManager *manager) {
    if (manager->totalLists >= MAX_LISTS) {
        printf("Maximum number of mailing lists reached.\n");
        return;
    }

    manager->lists[manager->totalLists].count = 0;
    manager->totalLists++;
    printf("New mailing list added. Total lists: %d\n", manager->totalLists);
}

// Function to add an email to a mailing list
void addEmailToList(MailingListManager *manager, int listIndex, const char *email) {
    if (listIndex < 0 || listIndex >= manager->totalLists) {
        printf("Invalid mailing list index.\n");
        return;
    }
    MailingList *list = &manager->lists[listIndex];
    if (list->count >= MAX_EMAILS) {
        printf("Maximum number of emails in this list reached.\n");
        return;
    }

    strcpy(list->emails[list->count], email);
    list->count++;
    printf("Email %s added to list %d.\n", email, listIndex);
}

// Function to display a mailing list
void displayMailingList(MailingListManager *manager, int listIndex) {
    if (listIndex < 0 || listIndex >= manager->totalLists) {
        printf("Invalid mailing list index.\n");
        return;
    }

    MailingList *list = &manager->lists[listIndex];
    printf("Mailing List %d:\n", listIndex);
    for (int i = 0; i < list->count; i++) {
        printf(" - %s\n", list->emails[i]);
    }
}

// Function to remove an email from a mailing list
void removeEmailFromList(MailingListManager *manager, int listIndex, const char *email) {
    if (listIndex < 0 || listIndex >= manager->totalLists) {
        printf("Invalid mailing list index.\n");
        return;
    }

    MailingList *list = &manager->lists[listIndex];
    for (int i = 0; i < list->count; i++) {
        if (strcmp(list->emails[i], email) == 0) {
            // Shift remaining emails left
            for (int j = i; j < list->count - 1; j++) {
                strcpy(list->emails[j], list->emails[j + 1]);
            }
            list->count--;
            printf("Email %s removed from list %d.\n", email, listIndex);
            return;
        }
    }
    printf("Email %s not found in list %d.\n", email, listIndex);
}

// Function to delete a mailing list
void deleteMailingList(MailingListManager *manager, int listIndex) {
    if (listIndex < 0 || listIndex >= manager->totalLists) {
        printf("Invalid mailing list index.\n");
        return;
    }
    
    // Shift lists left
    for (int i = listIndex; i < manager->totalLists - 1; i++) {
        manager->lists[i] = manager->lists[i + 1];
    }
    manager->totalLists--;
    printf("Mailing list %d deleted.\n", listIndex);
}

// Function to save mailing lists to a file
void saveMailingListsToFile(MailingListManager *manager) {
    FILE *file = fopen("mailing_lists.txt", "w");
    if (!file) {
        printf("Could not open file for writing.\n");
        return;
    }

    for (int i = 0; i < manager->totalLists; i++) {
        fprintf(file, "List %d:\n", i);
        for (int j = 0; j < manager->lists[i].count; j++) {
            fprintf(file, " - %s\n", manager->lists[i].emails[j]);
        }
    }

    fclose(file);
    printf("Mailing lists saved to file.\n");
}

int main() {
    MailingListManager manager;
    initMailingListManager(&manager);
    
    addMailingList(&manager);
    addEmailToList(&manager, 0, "alice@example.com");
    addEmailToList(&manager, 0, "bob@example.com");
    
    addMailingList(&manager);
    addEmailToList(&manager, 1, "charlie@example.com");
    
    displayMailingList(&manager, 0);
    displayMailingList(&manager, 1);

    removeEmailFromList(&manager, 0, "bob@example.com");
    displayMailingList(&manager, 0);

    deleteMailingList(&manager, 1);
    
    saveMailingListsToFile(&manager);

    return 0;
}