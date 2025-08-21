//MISTRAL-7B DATASET v1.0 Category: Digital Diary ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define DIARY_SIZE 50
#define ENTRY_SIZE 200

typedef struct {
    char title[50];
    char content[200];
    time_t timestamp;
} DiaryEntry;

void saveEntry(DiaryEntry *entries, int index) {
    time_t now;
    DiaryEntry *entry = &entries[index];

    printf("Enter title: ");
    scanf("%s", entry->title);
    printf("Enter content: ");
    getchar();
    fgets(entry->content, ENTRY_SIZE, stdin);
    entry->timestamp = time(NULL);
}

void loadEntry(DiaryEntry *entries, int index) {
    DiaryEntry *entry = &entries[index];
    printf("\nTitle: %s", entry->title);
    printf("\nContent: %s", entry->content);
    printf("\nTimestamp: %s", ctime(&entry->timestamp));
}

int main() {
    int i, choice;
    DiaryEntry entries[DIARY_SIZE];

    for (i = 0; i < DIARY_SIZE; i++) {
        entries[i].timestamp = 0;
    }

    while (1) {
        printf("\n1. Save Entry\n2. Load Entry\n3. Exit\nEnter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: {
                int index;
                for (index = 0; index < DIARY_SIZE; index++) {
                    if (entries[index].timestamp == 0) {
                        saveEntry(entries, index);
                        printf("Entry saved successfully!\n");
                        break;
                    }
                }
                if (index == DIARY_SIZE) {
                    printf("Diary is full!\n");
                }
                break;
            }

            case 2: {
                int index;
                printf("Enter index of the entry you want to load: ");
                scanf("%d", &index);

                if (entries[index].timestamp != 0) {
                    loadEntry(entries, index);
                } else {
                    printf("Invalid index!\n");
                }

                break;
            }

            case 3:
                exit(0);

            default:
                printf("Invalid choice!\n");
        }
    }

    return 0;
}