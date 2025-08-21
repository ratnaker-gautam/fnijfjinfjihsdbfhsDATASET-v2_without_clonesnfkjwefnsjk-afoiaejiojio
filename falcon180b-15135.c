//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_ENTRIES 1000
#define MAX_ENTRY_LENGTH 5000

typedef struct {
    char date[20];
    char entry[MAX_ENTRY_LENGTH];
} Entry;

Entry entries[MAX_ENTRIES];
int num_entries = 0;

void add_entry(char* date, char* entry) {
    if (num_entries >= MAX_ENTRIES) {
        printf("Error: Maximum number of entries reached.\n");
        return;
    }

    strcpy(entries[num_entries].date, date);
    strcpy(entries[num_entries].entry, entry);
    num_entries++;
}

void print_entries() {
    if (num_entries == 0) {
        printf("No entries found.\n");
        return;
    }

    printf("Entries:\n");
    for (int i = 0; i < num_entries; i++) {
        printf("%s - %s\n", entries[i].date, entries[i].entry);
    }
}

void search_entries(char* keyword) {
    if (num_entries == 0) {
        printf("No entries found.\n");
        return;
    }

    printf("Search results:\n");
    for (int i = 0; i < num_entries; i++) {
        if (strstr(entries[i].entry, keyword)!= NULL) {
            printf("%s - %s\n", entries[i].date, entries[i].entry);
        }
    }
}

int main() {
    printf("Welcome to your digital diary!\n");

    while (1) {
        printf("Please choose an option:\n");
        printf("1. Add entry\n");
        printf("2. Print entries\n");
        printf("3. Search entries\n");
        printf("4. Exit\n");

        char option;
        scanf("%c", &option);

        switch (option) {
            case '1':
                char date[20];
                char entry[MAX_ENTRY_LENGTH];
                printf("Enter date (YYYY-MM-DD): ");
                scanf("%s", date);
                printf("Enter entry:\n");
                fgets(entry, MAX_ENTRY_LENGTH, stdin);
                entry[strcspn(entry, "\n")] = '\0'; // Remove newline character
                add_entry(date, entry);
                break;
            case '2':
                print_entries();
                break;
            case '3':
                char keyword[MAX_ENTRY_LENGTH];
                printf("Enter keyword to search: ");
                scanf("%s", keyword);
                search_entries(keyword);
                break;
            case '4':
                printf("Exiting program...\n");
                exit(0);
            default:
                printf("Invalid option.\n");
        }
    }

    return 0;
}