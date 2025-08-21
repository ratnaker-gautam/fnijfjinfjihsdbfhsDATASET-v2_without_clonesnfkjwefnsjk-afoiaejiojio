//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ENTRIES 1000
#define MAX_ENTRY_LENGTH 500

typedef struct {
    char date[20];
    char mood[20];
    char entry[MAX_ENTRY_LENGTH];
} diary_entry;

diary_entry entries[MAX_ENTRIES];
int num_entries = 0;

void add_entry() {
    printf("Enter date (YYYY-MM-DD): ");
    scanf("%s", entries[num_entries].date);
    printf("Enter mood: ");
    scanf("%s", entries[num_entries].mood);
    printf("Enter entry: ");
    fgets(entries[num_entries].entry, MAX_ENTRY_LENGTH, stdin);
    num_entries++;
}

void view_entries() {
    printf("Date\tMood\tEntry\n");
    for (int i = 0; i < num_entries; i++) {
        printf("%s\t%s\t%s\n", entries[i].date, entries[i].mood, entries[i].entry);
    }
}

void search_entries(char *keyword) {
    printf("Search results:\n");
    for (int i = 0; i < num_entries; i++) {
        if (strstr(entries[i].entry, keyword)!= NULL) {
            printf("%s\t%s\t%s\n", entries[i].date, entries[i].mood, entries[i].entry);
        }
    }
}

int main() {
    printf("Welcome to your digital diary!\n");
    while (1) {
        printf("\nOptions:\n1. Add entry\n2. View entries\n3. Search entries\n4. Exit\n");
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
                printf("Enter keyword to search: ");
                scanf("%s", keyword);
                search_entries(keyword);
                break;
            case 4:
                printf("Goodbye!\n");
                exit(0);
            default:
                printf("Invalid choice.\n");
        }
    }
    return 0;
}