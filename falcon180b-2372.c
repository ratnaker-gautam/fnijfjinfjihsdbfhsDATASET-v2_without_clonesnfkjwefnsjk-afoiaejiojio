//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ENTRIES 100

struct entry {
    time_t timestamp;
    char content[500];
};

void add_entry(struct entry* entries, int count, char* content) {
    if (count >= MAX_ENTRIES) {
        printf("Sorry, you have reached the maximum number of entries.\n");
        return;
    }

    time_t ts = time(NULL);
    struct tm* tm = localtime(&ts);
    char timestamp_str[30];
    strftime(timestamp_str, 30, "%Y-%m-%d %H:%M:%S", tm);

    strncpy(entries[count].content, content, 500);
    entries[count].timestamp = ts;

    printf("Entry added at %s:\n%s\n", timestamp_str, entries[count].content);
}

void view_entries(struct entry* entries, int count) {
    if (count == 0) {
        printf("You have not added any entries.\n");
        return;
    }

    for (int i = 0; i < count; i++) {
        printf("Entry %d:\n%s\n", i+1, entries[i].content);
    }
}

int main() {
    struct entry entries[MAX_ENTRIES];
    int count = 0;

    while (1) {
        printf("1. Add entry\n2. View entries\n3. Exit\n");
        int choice;
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                char content[500];
                printf("Enter your entry:\n");
                scanf("%[^\n]", content);
                add_entry(entries, count, content);
                break;

            case 2:
                view_entries(entries, count);
                break;

            case 3:
                exit(0);

            default:
                printf("Invalid choice.\n");
        }
    }

    return 0;
}