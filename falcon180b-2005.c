//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <ctype.h>

#define MAX_ENTRIES 100
#define MAX_ENTRY_LENGTH 500

typedef struct {
    char date[20];
    char entry[MAX_ENTRY_LENGTH];
} Entry;

Entry entries[MAX_ENTRIES];
int num_entries;

void add_entry() {
    char date_str[20];
    time_t now = time(NULL);
    struct tm *time_info = localtime(&now);
    strftime(date_str, sizeof(date_str), "%Y-%m-%d", time_info);

    printf("Enter your entry for %s:\n", date_str);
    fgets(entries[num_entries].entry, MAX_ENTRY_LENGTH, stdin);

    strcpy(entries[num_entries].date, date_str);
    num_entries++;
}

void view_entries() {
    printf("Diary Entries:\n");
    for (int i = 0; i < num_entries; i++) {
        printf("%s: %s\n", entries[i].date, entries[i].entry);
    }
}

void search_entries(char *keyword) {
    printf("Search results for '%s':\n", keyword);
    for (int i = 0; i < num_entries; i++) {
        if (strstr(entries[i].entry, keyword)) {
            printf("%s: %s\n", entries[i].date, entries[i].entry);
        }
    }
}

int main() {
    printf("Welcome to your digital diary!\n");
    printf("What would you like to do?\n");
    printf("1. Add an entry\n");
    printf("2. View entries\n");
    printf("3. Search entries\n");
    printf("4. Quit\n");

    int choice;
    scanf("%d", &choice);

    switch (choice) {
        case 1:
            add_entry();
            break;
        case 2:
            view_entries();
            break;
        case 3:
            char keyword[MAX_ENTRY_LENGTH];
            printf("Enter a keyword to search: ");
            fgets(keyword, MAX_ENTRY_LENGTH, stdin);
            search_entries(keyword);
            break;
        case 4:
            printf("Goodbye!\n");
            break;
        default:
            printf("Invalid choice.\n");
    }

    return 0;
}