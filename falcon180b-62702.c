//Falcon-180B DATASET v1.0 Category: Phone Book ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ENTRIES 100

typedef struct {
    char name[100];
    char phone[20];
} Entry;

void add_entry(Entry *entries, int count) {
    printf("Enter name: ");
    scanf("%s", entries[count].name);
    printf("Enter phone number: ");
    scanf("%s", entries[count].phone);
    count++;
}

void display_entries(Entry *entries, int count) {
    printf("Name\tPhone\n");
    for (int i = 0; i < count; i++) {
        printf("%s\t%s\n", entries[i].name, entries[i].phone);
    }
}

void search_entry(Entry *entries, int count, char *name) {
    for (int i = 0; i < count; i++) {
        if (strcmp(entries[i].name, name) == 0) {
            printf("Name: %s\nPhone: %s\n", entries[i].name, entries[i].phone);
            return;
        }
    }
    printf("Entry not found.\n");
}

int main() {
    Entry entries[MAX_ENTRIES];
    int count = 0;

    while (count < MAX_ENTRIES) {
        printf("1. Add entry\n2. Display entries\n3. Search entry\n4. Exit\n");
        int choice;
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                add_entry(entries, count);
                break;
            case 2:
                display_entries(entries, count);
                break;
            case 3:
                char name[100];
                printf("Enter name to search: ");
                scanf("%s", name);
                search_entry(entries, count, name);
                break;
            case 4:
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice.\n");
        }
    }

    return 0;
}