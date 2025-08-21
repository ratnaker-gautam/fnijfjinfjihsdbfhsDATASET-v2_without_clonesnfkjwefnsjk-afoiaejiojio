//MISTRAL-7B DATASET v1.0 Category: Digital Diary ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ENTRIES 100
#define ENTRY_SIZE 256

struct Entry {
    time_t timestamp;
    char content[ENTRY_SIZE];
};

struct Diary {
    struct Entry entries[MAX_ENTRIES];
    int count;
};

void diary_add_entry(struct Diary *diary, const char *content) {
    if (diary->count >= MAX_ENTRIES) {
        puts("Diary is full!");
        return;
    }
    strcpy(diary->entries[diary->count].content, content);
    diary->entries[diary->count].timestamp = time(NULL);
    diary->count++;
}

int main() {
    struct Diary diary;
    diary.count = 0;

    while (1) {
        printf("\nDigital Diary v1.0\n");
        printf("--------------------\n");
        printf("1. Add Entry\n");
        printf("2. View Entries\n");
        printf("3. Exit\n");
        printf("Choose an option: ");

        int choice;
        scanf("%d", &choice);

        switch (choice) {
            case 1: {
                char content[ENTRY_SIZE];
                printf("Enter your entry: ");
                fgets(content, ENTRY_SIZE, stdin);
                diary_add_entry(&diary, content);
                printf("Entry added successfully!\n");
                break;
            }
            case 2: {
                if (diary.count == 0) {
                    puts("No entries to view.");
                    break;
                }
                printf("Entries:\n");
                for (int i = 0; i < diary.count; i++) {
                    struct Entry *entry = &diary.entries[i];
                    printf("%d. [%s]\n", i + 1, ctime(&entry->timestamp));
                    printf("%s", entry->content);
                }
                break;
            }
            case 3:
                return 0;
            default:
                puts("Invalid option.");
                break;
        }
    }

    return 0;
}