//Gemma-7B DATASET v1.0 Category: Digital Diary ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct Entry {
    char title[50];
    char content[1000];
    struct Entry* next;
} Entry;

Entry* insertEntry(Entry* head) {
    Entry* newEntry = malloc(sizeof(Entry));

    printf("Enter title: ");
    scanf("%s", newEntry->title);

    printf("Enter content: ");
    scanf("%s", newEntry->content);

    newEntry->next = head;
    head = newEntry;

    return head;
}

void printEntries(Entry* head) {
    Entry* currentEntry = head;

    while (currentEntry) {
        printf("Title: %s\n", currentEntry->title);
        printf("Content: %s\n", currentEntry->content);
        printf("\n");

        currentEntry = currentEntry->next;
    }
}

int main() {
    Entry* head = NULL;

    while (1) {
        printf("Enter 1 to insert, 2 to print, 3 to exit: ");
        int choice = scanf("%d");

        switch (choice) {
            case 1:
                head = insertEntry(head);
                break;
            case 2:
                printEntries(head);
                break;
            case 3:
                exit(0);
            default:
                printf("Invalid input.\n");
        }
    }

    return 0;
}