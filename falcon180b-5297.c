//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_ENTRIES 100
#define MAX_ENTRY_LENGTH 1000

typedef struct {
    char date[20];
    char entry[MAX_ENTRY_LENGTH];
} Entry;

Entry entries[MAX_ENTRIES];
int num_entries = 0;

void add_entry(char* date, char* entry) {
    strcpy(entries[num_entries].date, date);
    strcpy(entries[num_entries].entry, entry);
    num_entries++;
}

void view_entries() {
    printf("Digital Diary Entries:\n");
    for (int i = 0; i < num_entries; i++) {
        printf("\nDate: %s\nEntry:\n%s\n", entries[i].date, entries[i].entry);
    }
}

void search_entries(char* keyword) {
    printf("Search Results:\n");
    for (int i = 0; i < num_entries; i++) {
        if (strstr(entries[i].entry, keyword)!= NULL) {
            printf("\nDate: %s\nEntry:\n%s\n", entries[i].date, entries[i].entry);
        }
    }
}

int main() {
    char choice;
    do {
        printf("\nDigital Diary\n");
        printf("1. Add Entry\n2. View Entries\n3. Search Entries\n4. Exit\n");
        printf("Enter your choice: ");
        scanf("%c", &choice);

        switch (choice) {
        case '1':
            char date[20];
            char entry[MAX_ENTRY_LENGTH];
            printf("\nEnter date (YYYY-MM-DD): ");
            scanf("%s", date);
            printf("Enter entry:\n");
            fgets(entry, MAX_ENTRY_LENGTH, stdin);
            entry[strcspn(entry, "\n")] = '\0';
            add_entry(date, entry);
            printf("\nEntry added!\n");
            break;
        case '2':
            view_entries();
            break;
        case '3':
            char keyword[MAX_ENTRY_LENGTH];
            printf("\nEnter keyword to search: ");
            scanf("%s", keyword);
            search_entries(keyword);
            break;
        case '4':
            printf("\nExiting...\n");
            break;
        default:
            printf("\nInvalid choice! Please try again.\n");
        }
    } while (choice!= '4');

    return 0;
}