//GPT-4o-mini DATASET v1.0 Category: Digital Diary ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ENTRIES 100
#define MAX_TITLE_LENGTH 50
#define MAX_CONTENT_LENGTH 500

typedef struct {
    char title[MAX_TITLE_LENGTH];
    char content[MAX_CONTENT_LENGTH];
    time_t date_created;
} DiaryEntry;

typedef struct {
    DiaryEntry entries[MAX_ENTRIES];
    int count;
} Diary;

// Function Declarations
void initializeDiary(Diary *diary);
void addEntry(Diary *diary);
void viewEntries(const Diary *diary);
void searchEntries(const Diary *diary);
void deleteEntry(Diary *diary);
void displayMenu();
void getCurrentDate(char *buffer, size_t size);

int main() {
    Diary myDiary;
    initializeDiary(&myDiary);

    int choice;
    
    while (1) {
        displayMenu();
        printf("Select an option: ");
        scanf("%d", &choice);
        getchar(); // To consume the newline character

        switch (choice) {
            case 1:
                addEntry(&myDiary);
                break;
            case 2:
                viewEntries(&myDiary);
                break;
            case 3:
                searchEntries(&myDiary);
                break;
            case 4:
                deleteEntry(&myDiary);
                break;
            case 5:
                printf("Exiting the Digital Diary. Goodbye!\n");
                exit(0);
            default:
                printf("Invalid option. Please try again.\n");
        }
    }

    return 0;
}

void initializeDiary(Diary *diary) {
    diary->count = 0;
}

void addEntry(Diary *diary) {
    if (diary->count >= MAX_ENTRIES) {
        printf("Diary is full! Cannot add more entries.\n");
        return;
    }

    DiaryEntry *entry = &diary->entries[diary->count];

    printf("Enter the title of the entry: ");
    fgets(entry->title, MAX_TITLE_LENGTH, stdin);
    entry->title[strcspn(entry->title, "\n")] = '\0'; // Remove the newline character

    printf("Enter the content of the entry: ");
    fgets(entry->content, MAX_CONTENT_LENGTH, stdin);
    entry->content[strcspn(entry->content, "\n")] = '\0'; // Remove the newline character

    entry->date_created = time(NULL);
    diary->count++;

    printf("Diary entry added successfully!\n");
}

void viewEntries(const Diary *diary) {
    if (diary->count == 0) {
        printf("No entries found in the Diary.\n");
        return;
    }

    for (int i = 0; i < diary->count; i++) {
        char date_buffer[20];
        getCurrentDate(date_buffer, sizeof(date_buffer));
        printf("\nEntry %d:\n", i + 1);
        printf("Title: %s\n", diary->entries[i].title);
        printf("Content: %s\n", diary->entries[i].content);
        printf("Created on: %s\n\n", ctime(&diary->entries[i].date_created));
    }
}

void searchEntries(const Diary *diary) {
    char query[MAX_TITLE_LENGTH];
    printf("Enter a keyword to search: ");
    fgets(query, MAX_TITLE_LENGTH, stdin);
    query[strcspn(query, "\n")] = '\0'; // Remove the newline character

    int found = 0;
    
    for (int i = 0; i < diary->count; i++) {
        if (strstr(diary->entries[i].title, query) != NULL || strstr(diary->entries[i].content, query) != NULL) {
            found = 1;
            printf("\nEntry %d:\n", i + 1);
            printf("Title: %s\n", diary->entries[i].title);
            printf("Content: %s\n", diary->entries[i].content);
            printf("Created on: %s", ctime(&diary->entries[i].date_created));
        }
    }
    if (!found) {
        printf("No entries found matching the keyword: %s\n", query);
    }
}

void deleteEntry(Diary *diary) {
    int index;
    printf("Enter the entry number to delete (1 to %d): ", diary->count);
    scanf("%d", &index);
    getchar(); // Consume the newline character

    if (index > 0 && index <= diary->count) {
        for (int i = index - 1; i < diary->count - 1; i++) {
            diary->entries[i] = diary->entries[i + 1];
        }
        diary->count--;
        printf("Entry %d deleted successfully!\n", index);
    } else {
        printf("Invalid entry number. Please try again.\n");
    }
}

void displayMenu() {
    printf("\n===== Digital Diary Menu =====\n");
    printf("1. Add Entry\n");
    printf("2. View Entries\n");
    printf("3. Search Entries\n");
    printf("4. Delete Entry\n");
    printf("5. Exit\n");
}

void getCurrentDate(char *buffer, size_t size) {
    struct tm *tm_info;
    char date[20];
    time_t timer;
    time(&timer);
    tm_info = localtime(&timer);
    strftime(date, sizeof(date), "%Y-%m-%d %H:%M:%S", tm_info);
    snprintf(buffer, size, "%s", date);
}