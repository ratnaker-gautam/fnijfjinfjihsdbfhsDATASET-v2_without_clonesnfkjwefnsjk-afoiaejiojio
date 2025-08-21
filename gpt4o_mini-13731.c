//GPT-4o-mini DATASET v1.0 Category: Digital Diary ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ENTRIES 100
#define TITLE_LENGTH 50
#define CONTENT_LENGTH 256

typedef struct {
    char title[TITLE_LENGTH];
    char content[CONTENT_LENGTH];
} DiaryEntry;

typedef struct {
    DiaryEntry entries[MAX_ENTRIES];
    int count;
} Diary;

void add_entry(Diary *diary) {
    if (diary->count >= MAX_ENTRIES) {
        printf("Diary is full. Cannot add new entry.\n");
        return;
    }
    printf("Enter title of the entry: ");
    getchar(); // Clear the input buffer
    fgets(diary->entries[diary->count].title, TITLE_LENGTH, stdin);
    diary->entries[diary->count].title[strcspn(diary->entries[diary->count].title, "\n")] = 0; // Remove newline

    printf("Enter the content of the entry: ");
    fgets(diary->entries[diary->count].content, CONTENT_LENGTH, stdin);
    diary->entries[diary->count].content[strcspn(diary->entries[diary->count].content, "\n")] = 0; // Remove newline

    diary->count++;
    printf("Entry added successfully!\n");
}

void view_entries(Diary *diary) {
    if (diary->count == 0) {
        printf("No entries in your diary.\n");
        return;
    }
    for (int i = 0; i < diary->count; i++) {
        printf("Entry %d:\n", i + 1);
        printf("Title: %s\n", diary->entries[i].title);
        printf("Content: %s\n\n", diary->entries[i].content);
    }
}

void search_entries(Diary *diary) {
    char search_term[TITLE_LENGTH];
    printf("Enter the title or a keyword to search: ");
    getchar(); // Clear the input buffer
    fgets(search_term, TITLE_LENGTH, stdin);
    search_term[strcspn(search_term, "\n")] = 0; // Remove newline

    int found = 0;
    for (int i = 0; i < diary->count; i++) {
        if (strstr(diary->entries[i].title, search_term) != NULL ||
            strstr(diary->entries[i].content, search_term) != NULL) {
            printf("Found Entry %d:\n", i + 1);
            printf("Title: %s\n", diary->entries[i].title);
            printf("Content: %s\n\n", diary->entries[i].content);
            found = 1;
        }
    }

    if (!found) {
        printf("No entries matching your search.\n");
    }
}

void display_menu() {
    printf("=== Sherlock's Digital Diary ===\n");
    printf("1. Add Diary Entry\n");
    printf("2. View Diary Entries\n");
    printf("3. Search Diary Entries\n");
    printf("4. Exit\n");
    printf("=================================\n");
}

int main() {
    Diary diary;
    diary.count = 0;

    int choice;
    do {
        display_menu();
        printf("Select an option: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1:
                add_entry(&diary);
                break;
            case 2:
                view_entries(&diary);
                break;
            case 3:
                search_entries(&diary);
                break;
            case 4:
                printf("Exiting the diary. Until next time!\n");
                break;
            default:
                printf("Invalid option. Please try again.\n");
        }
    } while (choice != 4);

    return 0;
}