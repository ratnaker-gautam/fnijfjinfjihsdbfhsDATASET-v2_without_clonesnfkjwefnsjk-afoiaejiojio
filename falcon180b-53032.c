//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ENTRIES 100

struct entry {
    time_t timestamp;
    char content[512];
};

struct entry diary[MAX_ENTRIES];
int num_entries = 0;

void add_entry(char* content) {
    if (num_entries >= MAX_ENTRIES) {
        printf("Diary is full!\n");
        return;
    }
    time_t now = time(NULL);
    struct tm* tm = localtime(&now);
    char timestamp_str[32];
    strftime(timestamp_str, sizeof(timestamp_str), "%Y-%m-%d %H:%M:%S", tm);
    printf("Added entry at %s:\n", timestamp_str);
    printf("%s\n", content);
    diary[num_entries].timestamp = now;
    strcpy(diary[num_entries].content, content);
    num_entries++;
}

void view_entries() {
    if (num_entries == 0) {
        printf("Diary is empty!\n");
        return;
    }
    for (int i = 0; i < num_entries; i++) {
        time_t entry_timestamp = diary[i].timestamp;
        struct tm* tm = localtime(&entry_timestamp);
        char timestamp_str[32];
        strftime(timestamp_str, sizeof(timestamp_str), "%Y-%m-%d %H:%M:%S", tm);
        printf("Entry %d (%s):\n", i+1, timestamp_str);
        printf("%s\n", diary[i].content);
    }
}

int main() {
    srand(time(NULL));
    int choice;
    do {
        printf("1. Add entry\n");
        printf("2. View entries\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        switch (choice) {
            case 1:
                char content[512];
                printf("Enter your diary entry (up to 512 characters): ");
                fgets(content, sizeof(content), stdin);
                add_entry(content);
                break;
            case 2:
                view_entries();
                break;
            case 3:
                printf("Goodbye!\n");
                break;
            default:
                printf("Invalid choice!\n");
        }
    } while (choice!= 3);
    return 0;
}