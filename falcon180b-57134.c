//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_ENTRIES 100
#define MAX_ENTRY_LENGTH 1000

struct entry {
    char text[MAX_ENTRY_LENGTH];
    time_t timestamp;
};

void add_entry(struct entry entries[], int num_entries, char* text) {
    if (num_entries >= MAX_ENTRIES) {
        printf("Error: Maximum number of entries reached.\n");
        return;
    }

    strncpy(entries[num_entries].text, text, MAX_ENTRY_LENGTH - 1);
    entries[num_entries].text[MAX_ENTRY_LENGTH - 1] = '\0';
    entries[num_entries].timestamp = time(NULL);
    num_entries++;
}

void display_entries(struct entry entries[], int num_entries) {
    printf("Digital Diary Entries:\n");
    for (int i = 0; i < num_entries; i++) {
        printf("Entry %d: %s\n", i + 1, entries[i].text);
        printf("Timestamp: %s\n", ctime(&entries[i].timestamp));
        printf("\n");
    }
}

int main() {
    struct entry entries[MAX_ENTRIES];
    int num_entries = 0;

    while (1) {
        printf("1. Add entry\n2. Display entries\n3. Exit\n");
        int choice;
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                char text[MAX_ENTRY_LENGTH];
                printf("Enter your entry:\n");
                fgets(text, MAX_ENTRY_LENGTH, stdin);
                text[strcspn(text, "\n")] = '\0';
                add_entry(entries, num_entries, text);
                break;
            case 2:
                display_entries(entries, num_entries);
                break;
            case 3:
                exit(0);
            default:
                printf("Invalid choice.\n");
        }
    }

    return 0;
}