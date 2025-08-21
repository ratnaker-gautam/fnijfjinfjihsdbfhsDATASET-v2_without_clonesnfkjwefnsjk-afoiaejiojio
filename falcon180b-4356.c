//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ENTRIES 1000
#define ENTRY_LENGTH 500

typedef struct {
    char date[20];
    char time[20];
    char entry[ENTRY_LENGTH];
} Entry;

Entry entries[MAX_ENTRIES];
int num_entries = 0;

void add_entry() {
    if (num_entries >= MAX_ENTRIES) {
        printf("Error: Maximum number of entries reached.\n");
        return;
    }

    time_t now = time(NULL);
    struct tm *tm = localtime(&now);
    strftime(entries[num_entries].date, 20, "%Y-%m-%d", tm);
    strftime(entries[num_entries].time, 20, "%H:%M:%S", tm);

    printf("Enter your diary entry:\n");
    fgets(entries[num_entries].entry, ENTRY_LENGTH, stdin);

    num_entries++;
}

void view_entries() {
    if (num_entries == 0) {
        printf("No entries yet.\n");
        return;
    }

    printf("Date | Time | Entry\n");
    for (int i = 0; i < num_entries; i++) {
        printf("%s | %s | %s\n", entries[i].date, entries[i].time, entries[i].entry);
    }
}

void search_entries(char *keyword) {
    if (num_entries == 0) {
        printf("No entries yet.\n");
        return;
    }

    printf("Search results:\n");
    for (int i = 0; i < num_entries; i++) {
        if (strstr(entries[i].entry, keyword)) {
            printf("%s | %s | %s\n", entries[i].date, entries[i].time, entries[i].entry);
        }
    }
}

int main() {
    srand(time(NULL));

    printf("Welcome to your digital diary!\n");
    printf("Press 1 to add an entry.\n");
    printf("Press 2 to view all entries.\n");
    printf("Press 3 to search for a keyword in your entries.\n");
    printf("Press 4 to exit.\n");

    int choice;
    while (1) {
        choice = rand() % 4;
        if (choice == 0) {
            add_entry();
        } else if (choice == 1) {
            view_entries();
        } else if (choice == 2) {
            char keyword[ENTRY_LENGTH];
            printf("Enter the keyword to search for: ");
            fgets(keyword, ENTRY_LENGTH, stdin);
            search_entries(keyword);
        } else if (choice == 3) {
            break;
        }
    }

    return 0;
}