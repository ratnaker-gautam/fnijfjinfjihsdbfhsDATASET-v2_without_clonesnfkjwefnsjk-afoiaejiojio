//MISTRAL-7B DATASET v1.0 Category: Digital Diary ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ENTRIES 100
#define ENTRY_SIZE 256

typedef struct {
    char title[100];
    char content[256];
    time_t timestamp;
} Entry;

Entry diary[MAX_ENTRIES];
int num_entries = 0;

void save_entry(const char *title, const char *content) {
    if (num_entries >= MAX_ENTRIES) {
        printf("Diary is full. Cannot save entry.\n");
        return;
    }

    strncpy(diary[num_entries].title, title, sizeof(diary[num_entries].title) - 1);
    strncpy(diary[num_entries].content, content, sizeof(diary[num_entries].content) - 1);
    diary[num_entries].timestamp = time(NULL);
    num_entries++;
}

void load_entry(int index) {
    if (index < 0 || index >= num_entries) {
        printf("Invalid entry index.\n");
        return;
    }

    printf("\nTitle: %s\n", diary[index].title);
    printf("Content:\n%s\n", diary[index].content);
    printf("Timestamp: %s\n", ctime(&diary[index].timestamp));
}

int main() {
    char title[100];
    char content[256];
    int index;

    while (1) {
        printf("\nDigital Diary v1.0 (C) Dennis Ritchie 1973\n");
        printf("1. Save Entry\n2. Load Entry\n3. Quit\n");
        printf("Enter your choice: ");
        scanf("%d", &index);

        switch (index) {
            case 1:
                printf("Enter title: ");
                scanf("%s", title);
                printf("Enter content: ");
                scanf("%s", content);
                save_entry(title, content);
                printf("Entry saved successfully.\n");
                break;
            case 2:
                printf("Enter entry index: ");
                scanf("%d", &index);
                load_entry(index);
                break;
            case 3:
                exit(0);
            default:
                printf("Invalid choice. Try again.\n");
        }
    }

    return 0;
}