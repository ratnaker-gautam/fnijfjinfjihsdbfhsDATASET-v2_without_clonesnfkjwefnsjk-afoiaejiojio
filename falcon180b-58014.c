//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ENTRIES 100

struct entry {
    time_t timestamp;
    char title[100];
    char content[1000];
};

void add_entry(struct entry *entries, int num_entries, char *title, char *content) {
    if (num_entries >= MAX_ENTRIES) {
        printf("Error: Maximum entries reached.\n");
        return;
    }

    time_t timestamp = time(NULL);
    strftime(entries[num_entries].timestamp, 26, "%Y-%m-%d %H:%M:%S", localtime(&timestamp));
    strncpy(entries[num_entries].title, title, 99);
    strncpy(entries[num_entries].content, content, 999);

    num_entries++;
}

void view_entries(struct entry *entries, int num_entries) {
    printf("Title\tTimestamp\tContent\n");
    for (int i = 0; i < num_entries; i++) {
        printf("%s\t%s\t%s\n", entries[i].title, entries[i].timestamp, entries[i].content);
    }
}

void delete_entry(struct entry *entries, int num_entries, char *title) {
    for (int i = 0; i < num_entries; i++) {
        if (strcmp(entries[i].title, title) == 0) {
            for (int j = i; j < num_entries - 1; j++) {
                entries[j] = entries[j + 1];
            }
            num_entries--;
            break;
        }
    }
}

int main() {
    struct entry entries[MAX_ENTRIES];
    int num_entries = 0;

    char title[100], content[1000];
    printf("Welcome to your digital diary!\n");
    while (1) {
        printf("\n");
        printf("1. Add entry\n");
        printf("2. View entries\n");
        printf("3. Delete entry\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &num_entries);

        switch (num_entries) {
        case 1:
            printf("Enter the title: ");
            scanf("%s", title);
            printf("Enter the content: ");
            fgets(content, 1000, stdin);
            content[strcspn(content, "\n")] = '\0';
            add_entry(entries, num_entries, title, content);
            break;

        case 2:
            view_entries(entries, num_entries);
            break;

        case 3:
            printf("Enter the title to delete: ");
            scanf("%s", title);
            delete_entry(entries, num_entries, title);
            break;

        case 4:
            printf("Goodbye!\n");
            exit(0);

        default:
            printf("Invalid choice.\n");
        }
    }

    return 0;
}