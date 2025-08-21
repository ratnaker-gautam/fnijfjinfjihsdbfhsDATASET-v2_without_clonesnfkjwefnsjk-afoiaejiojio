//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ENTRIES 100

struct entry {
    time_t timestamp;
    char message[MAX_ENTRIES];
};

void add_entry(struct entry *entries, int count, char *message) {
    if (count >= MAX_ENTRIES) {
        printf("Error: maximum number of entries reached.\n");
        return;
    }

    entries[count].timestamp = time(NULL);
    strncpy(entries[count].message, message, MAX_ENTRIES - 1);
    entries[count].message[MAX_ENTRIES - 1] = '\0';

    printf("Entry added:\n");
    printf("Timestamp: %s\n", ctime(&entries[count].timestamp));
    printf("Message: %s\n\n", entries[count].message);
}

void view_entries(struct entry *entries, int count) {
    if (count == 0) {
        printf("No entries found.\n");
        return;
    }

    printf("Entries:\n");
    for (int i = 0; i < count; i++) {
        printf("Timestamp: %s\n", ctime(&entries[i].timestamp));
        printf("Message: %s\n\n", entries[i].message);
    }
}

int main() {
    struct entry entries[MAX_ENTRIES];
    int count = 0;
    char message[MAX_ENTRIES];

    while (count < MAX_ENTRIES) {
        printf("Enter a message (up to %d characters):\n", MAX_ENTRIES - 1);
        fgets(message, MAX_ENTRIES, stdin);
        message[strcspn(message, "\n")] = '\0';

        add_entry(entries, count, message);
        count++;
    }

    int choice;
    while (1) {
        printf("1. View entries\n2. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                view_entries(entries, count);
                break;
            case 2:
                exit(0);
            default:
                printf("Invalid choice.\n");
        }
    }

    return 0;
}