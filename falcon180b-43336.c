//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_ENTRIES 100
#define MAX_ENTRY_LENGTH 1000

typedef struct {
    char date[20];
    char entry[MAX_ENTRY_LENGTH];
} Entry;

Entry entries[MAX_ENTRIES];
int num_entries = 0;

void add_entry(char* date, char* entry) {
    if (num_entries >= MAX_ENTRIES) {
        printf("Error: Diary is full!\n");
        return;
    }

    strcpy(entries[num_entries].date, date);
    strcpy(entries[num_entries].entry, entry);

    num_entries++;
}

void view_entries() {
    printf("Diary Entries:\n");
    for (int i = 0; i < num_entries; i++) {
        printf("%s: %s\n", entries[i].date, entries[i].entry);
    }
}

void search_entry(char* keyword) {
    printf("Searching for '%s'...\n", keyword);
    for (int i = 0; i < num_entries; i++) {
        if (strstr(entries[i].entry, keyword)!= NULL) {
            printf("%s: %s\n", entries[i].date, entries[i].entry);
        }
    }
}

int main() {
    srand(time(NULL));

    add_entry("01/01/2022", "Happy New Year!");
    add_entry("02/14/2022", "Valentine's Day with my love.");
    add_entry("03/17/2022", "St. Patrick's Day party with friends.");

    while (1) {
        printf("\nDigital Diary Menu:\n");
        printf("1. Add Entry\n");
        printf("2. View Entries\n");
        printf("3. Search Entry\n");
        printf("4. Exit\n");

        int choice;
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            {
                char date[20];
                sprintf(date, "%02d/%02d/%04d", rand() % 31 + 1, rand() % 12 + 1, rand() % 100 + 2000);
                char entry[MAX_ENTRY_LENGTH];
                printf("Enter your entry for %s:\n", date);
                scanf("%[^\n]s", entry);
                add_entry(date, entry);
                printf("Entry added successfully!\n");
                break;
            }
        case 2:
            view_entries();
            break;
        case 3:
            {
                char keyword[MAX_ENTRY_LENGTH];
                printf("Enter keyword to search:\n");
                scanf("%s", keyword);
                search_entry(keyword);
            }
            break;
        case 4:
            exit(0);
        default:
            printf("Invalid choice. Please try again.\n");
        }
    }

    return 0;
}