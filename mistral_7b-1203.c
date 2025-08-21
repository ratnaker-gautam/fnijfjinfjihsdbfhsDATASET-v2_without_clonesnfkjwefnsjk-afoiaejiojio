//MISTRAL-7B DATASET v1.0 Category: Digital Diary ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ENTRIES 10
#define ENTRY_SIZE 256

typedef struct {
    char title[128];
    char content[128];
    time_t timestamp;
} Entry;

Entry diary[MAX_ENTRIES];
int current_entry = 0;

void print_menu() {
    printf("\nDigital Diary\n");
    printf("=================\n");
    printf("1. New Entry\n");
    printf("2. View Last Entry\n");
    printf("3. View All Entries\n");
    printf("4. Delete Last Entry\n");
    printf("5. Exit\n");
}

void new_entry(const char* title, const char* content) {
    strcpy(diary[current_entry].title, title);
    strcpy(diary[current_entry].content, content);
    diary[current_entry].timestamp = time(NULL);
    current_entry = (current_entry + 1) % MAX_ENTRIES;
}

void view_last_entry() {
    if (current_entry == 0) {
        printf("No entries yet.\n");
        return;
    }

    printf("\nLast Entry:\n");
    printf("Title: %s\n", diary[current_entry - 1].title);
    printf("Content: %s\n", diary[current_entry - 1].content);
    printf("Timestamp: %s", ctime(&diary[current_entry - 1].timestamp));
}

void view_all_entries() {
    int i;

    printf("\nAll Entries:\n");
    for (i = 0; i < MAX_ENTRIES; i++) {
        if (i == current_entry) continue;

        printf("\nEntry %d:\n", i);
        printf("Title: %s\n", diary[i].title);
        printf("Content: %s\n", diary[i].content);
        printf("Timestamp: %s", ctime(&diary[i].timestamp));
    }
}

int main() {
    char title[128], content[128];
    int choice;

    while (1) {
        print_menu();
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter title: ");
                scanf("%s", title);
                printf("Enter content: ");
                scanf("%s", content);
                new_entry(title, content);
                printf("Entry added successfully.\n");
                break;
            case 2:
                view_last_entry();
                break;
            case 3:
                view_all_entries();
                break;
            case 4:
                if (current_entry > 0) {
                    current_entry--;
                    printf("Last entry deleted successfully.\n");
                } else {
                    printf("No entries to delete.\n");
                }
                break;
            case 5:
                exit(0);
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }

    return 0;
}