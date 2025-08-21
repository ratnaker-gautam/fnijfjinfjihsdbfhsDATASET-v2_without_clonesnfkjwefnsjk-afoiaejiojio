//GEMINI-pro DATASET v1.0 Category: Digital Diary ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ENTRIES 100

typedef struct {
    char *title;
    char *content;
    int timestamp;
} entry;

void init_entry(entry *e) {
    e->title = NULL;
    e->content = NULL;
    e->timestamp = 0;
}

void free_entry(entry *e) {
    if (e->title) free(e->title);
    if (e->content) free(e->content);
    init_entry(e);
}

void add_entry(entry *entries, int *count) {
    if (*count >= MAX_ENTRIES) {
        printf("Error: Maximum number of entries reached.\n");
        return;
    }

    entry e;
    init_entry(&e);

    printf("Title: ");
    char buffer[1024];
    fgets(buffer, sizeof(buffer), stdin);
    buffer[strlen(buffer) - 1] = '\0';  // Remove newline
    e.title = strdup(buffer);

    printf("Content: ");
    fgets(buffer, sizeof(buffer), stdin);
    buffer[strlen(buffer) - 1] = '\0';  // Remove newline
    e.content = strdup(buffer);

    e.timestamp = time(NULL);

    entries[*count] = e;
    *count += 1;
}

void list_entries(entry *entries, int count) {
    if (count == 0) {
        printf("No entries found.\n");
        return;
    }

    for (int i = 0; i < count; i++) {
        printf("%d. %s\n", i + 1, entries[i].title);
    }
}

void read_entry(entry *entries, int count) {
    int index;
    printf("Enter entry number: ");
    scanf("%d", &index);

    if (index < 1 || index > count) {
        printf("Error: Invalid entry number.\n");
        return;
    }

    entry e = entries[index - 1];
    printf("Title: %s\n", e.title);
    printf("Content: %s\n", e.content);
    printf("Timestamp: %d\n", e.timestamp);
}

void edit_entry(entry *entries, int count) {
    int index;
    printf("Enter entry number: ");
    scanf("%d", &index);

    if (index < 1 || index > count) {
        printf("Error: Invalid entry number.\n");
        return;
    }

    entry e = entries[index - 1];
    printf("Title: %s\n", e.title);
    printf("Content: %s\n", e.content);

    printf("Enter new title: ");
    char buffer[1024];
    fgets(buffer, sizeof(buffer), stdin);
    buffer[strlen(buffer) - 1] = '\0';  // Remove newline
    free(e.title);
    e.title = strdup(buffer);

    printf("Enter new content: ");
    fgets(buffer, sizeof(buffer), stdin);
    buffer[strlen(buffer) - 1] = '\0';  // Remove newline
    free(e.content);
    e.content = strdup(buffer);

    e.timestamp = time(NULL);

    entries[index - 1] = e;
}

void delete_entry(entry *entries, int *count) {
    int index;
    printf("Enter entry number: ");
    scanf("%d", &index);

    if (index < 1 || index > *count) {
        printf("Error: Invalid entry number.\n");
        return;
    }

    free_entry(&entries[index - 1]);

    for (int i = index; i < *count; i++) {
        entries[i - 1] = entries[i];
    }

    *count -= 1;
}

int main() {
    entry entries[MAX_ENTRIES];
    for (int i = 0; i < MAX_ENTRIES; i++) {
        init_entry(&entries[i]);
    }

    int count = 0;

    while (1) {
        printf("\nCyberpunk Digital Diary\n");
        printf("------------------------\n");
        printf("1. Add entry\n");
        printf("2. List entries\n");
        printf("3. Read entry\n");
        printf("4. Edit entry\n");
        printf("5. Delete entry\n");
        printf("6. Exit\n");
        printf("------------------------\n");
        printf("Enter your choice: ");

        int choice;
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                add_entry(entries, &count);
                break;
            case 2:
                list_entries(entries, count);
                break;
            case 3:
                read_entry(entries, count);
                break;
            case 4:
                edit_entry(entries, count);
                break;
            case 5:
                delete_entry(entries, &count);
                break;
            case 6:
                printf("Exiting...\n");
                for (int i = 0; i < count; i++) {
                    free_entry(&entries[i]);
                }
                return 0;
            default:
                printf("Error: Invalid choice.\n");
        }
    }

    return 0;
}