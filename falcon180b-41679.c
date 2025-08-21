//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <ctype.h>

typedef struct {
    char date[11];
    char title[101];
    char entry[1001];
} diary_entry;

void create_entry(diary_entry* entry) {
    time_t now = time(NULL);
    struct tm* tm = localtime(&now);
    strftime(entry->date, 11, "%Y-%m-%d", tm);
    printf("Enter title for entry: ");
    scanf("%[^\n]", entry->title);
    printf("Enter content for entry: ");
    scanf("%[^\n]", entry->entry);
}

void view_entry(diary_entry entry) {
    printf("\n%s\n%s\n%s\n", entry.date, entry.title, entry.entry);
}

void search_entry(diary_entry* entries, int num_entries, char* keyword) {
    printf("\nSearch results:\n");
    for (int i = 0; i < num_entries; i++) {
        if (strstr(entries[i].title, keyword)!= NULL || strstr(entries[i].entry, keyword)!= NULL) {
            view_entry(entries[i]);
        }
    }
}

void delete_entry(diary_entry* entries, int* num_entries, int index) {
    for (int i = index; i < *num_entries - 1; i++) {
        entries[i] = entries[i+1];
    }
    (*num_entries)--;
}

int main() {
    diary_entry entry;
    diary_entry entries[100];
    int num_entries = 0;

    while (1) {
        printf("\nDigital Diary\n");
        printf("1. Create entry\n2. View entries\n3. Search entries\n4. Delete entry\n5. Exit\n");
        int choice;
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                create_entry(&entry);
                entries[num_entries] = entry;
                num_entries++;
                break;
            case 2:
                printf("\nEntries:\n");
                for (int i = 0; i < num_entries; i++) {
                    view_entry(entries[i]);
                }
                break;
            case 3:
                printf("Enter keyword to search: ");
                char keyword[101];
                scanf("%[^\n]", keyword);
                search_entry(entries, num_entries, keyword);
                break;
            case 4:
                printf("Enter index of entry to delete: ");
                int index;
                scanf("%d", &index);
                delete_entry(entries, &num_entries, index);
                break;
            case 5:
                exit(0);
            default:
                printf("Invalid choice.\n");
        }
    }

    return 0;
}