//Falcon2-11B DATASET v1.0 Category: Digital Diary ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ENTRIES 100

typedef struct {
    char entry[100];
    int date;
    int timestamp;
} diary_entry;

diary_entry diary[MAX_ENTRIES];
int num_entries = 0;

void add_entry() {
    if (num_entries == MAX_ENTRIES) {
        printf("Diary is full, cannot add more entries.\n");
        return;
    }

    char entry_date[10];
    printf("Enter entry date (MM/DD/YYYY): ");
    scanf("%s", entry_date);

    int date_parsed = atoi(entry_date);
    if (date_parsed < 1 || date_parsed > 31) {
        printf("Invalid date format, please try again.\n");
        return;
    }

    diary_entry new_entry;
    new_entry.entry[0] = '\0';
    printf("Enter entry: ");
    scanf("%s", new_entry.entry);

    new_entry.date = date_parsed;
    new_entry.timestamp = time(NULL);

    diary[num_entries] = new_entry;
    num_entries++;
}

void view_entry(int index) {
    if (index < 0 || index >= num_entries) {
        printf("Invalid entry index, please try again.\n");
        return;
    }

    diary_entry entry = diary[index];
    printf("Entry #%d:\n", index + 1);
    printf("Date: %d-%d-%d\n", entry.date / 100, (entry.date % 100) / 10, entry.date % 10);
    printf("Entry: %s\n", entry.entry);
    printf("Timestamp: %ld\n", entry.timestamp);
}

void exit_program() {
    printf("Exiting program...\n");
    exit(0);
}

int main() {
    int choice;

    while (1) {
        printf("Digital Diary\n");
        printf("1. Add entry\n");
        printf("2. View entry\n");
        printf("3. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                add_entry();
                break;
            case 2:
                int index;
                printf("Enter entry index: ");
                scanf("%d", &index);
                view_entry(index - 1);
                break;
            case 3:
                exit_program();
                break;
            default:
                printf("Invalid choice, please try again.\n");
        }
    }

    return 0;
}