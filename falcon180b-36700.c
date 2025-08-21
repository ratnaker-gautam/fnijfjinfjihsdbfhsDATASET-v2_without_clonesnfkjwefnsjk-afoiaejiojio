//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_ENTRIES 1000
#define MAX_ENTRY_LENGTH 5000

typedef struct {
    char date[20];
    char entry[MAX_ENTRY_LENGTH];
} diary_entry;

void add_entry(diary_entry* diary, int num_entries, char* date, char* entry) {
    if (num_entries >= MAX_ENTRIES) {
        printf("Error: Diary is full.\n");
        return;
    }

    strcpy(diary[num_entries].date, date);
    strcpy(diary[num_entries].entry, entry);

    num_entries++;
}

void display_entries(diary_entry* diary, int num_entries) {
    if (num_entries == 0) {
        printf("Diary is empty.\n");
        return;
    }

    printf("Diary:\n");
    for (int i = 0; i < num_entries; i++) {
        printf("%s: %s\n", diary[i].date, diary[i].entry);
    }
}

int main() {
    diary_entry diary[MAX_ENTRIES];
    int num_entries = 0;

    while (1) {
        printf("Digital Diary\n");
        printf("1. Add entry\n");
        printf("2. Display entries\n");
        printf("3. Exit\n");

        int choice;
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            char date[20];
            printf("Enter date (YYYY-MM-DD): ");
            scanf("%s", date);

            char entry[MAX_ENTRY_LENGTH];
            printf("Enter entry:\n");
            fgets(entry, MAX_ENTRY_LENGTH, stdin);

            add_entry(diary, num_entries, date, entry);
            break;

        case 2:
            display_entries(diary, num_entries);
            break;

        case 3:
            exit(0);

        default:
            printf("Invalid choice.\n");
        }
    }

    return 0;
}