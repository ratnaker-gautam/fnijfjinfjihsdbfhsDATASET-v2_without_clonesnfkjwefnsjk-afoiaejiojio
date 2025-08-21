//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_ENTRIES 1000
#define MAX_ENTRY_LENGTH 1000

typedef struct {
    char date[20];
    char entry[MAX_ENTRY_LENGTH];
} diary_entry;

int num_entries = 0;
diary_entry entries[MAX_ENTRIES];

void add_entry(char *date, char *entry) {
    strcpy(entries[num_entries].date, date);
    strcpy(entries[num_entries].entry, entry);
    num_entries++;
}

void print_entries(int start_index, int num_entries_to_print) {
    for (int i = start_index; i < start_index + num_entries_to_print && i < num_entries; i++) {
        printf("%s: %s\n", entries[i].date, entries[i].entry);
    }
}

int main() {
    add_entry("2022-01-01", "Happy New Year!");
    add_entry("2022-01-02", "Went for a run in the park.");
    add_entry("2022-01-03", "Started learning how to code.");
    add_entry("2022-01-04", "Had a delicious pizza for dinner.");
    add_entry("2022-01-05", "Watched a movie with friends.");

    int choice;
    do {
        printf("Digital Diary\n");
        printf("1. Add entry\n");
        printf("2. Print entries\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            char date[20];
            char entry[MAX_ENTRY_LENGTH];
            printf("Enter date (YYYY-MM-DD): ");
            scanf("%s", date);
            printf("Enter entry: ");
            scanf("%s", entry);
            add_entry(date, entry);
            break;
        case 2:
            int start_index, num_entries_to_print;
            printf("Enter start index: ");
            scanf("%d", &start_index);
            printf("Enter number of entries to print: ");
            scanf("%d", &num_entries_to_print);
            print_entries(start_index, num_entries_to_print);
            break;
        case 3:
            exit(0);
        default:
            printf("Invalid choice.\n");
        }
    } while (choice!= 3);

    return 0;
}