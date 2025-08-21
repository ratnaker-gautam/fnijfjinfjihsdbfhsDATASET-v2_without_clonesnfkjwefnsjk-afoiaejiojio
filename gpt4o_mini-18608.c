//GPT-4o-mini DATASET v1.0 Category: Digital Diary ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ENTRIES 100
#define TITLE_LENGTH 50
#define CONTENT_LENGTH 500
#define DATE_LENGTH 20

typedef struct {
    char title[TITLE_LENGTH];
    char content[CONTENT_LENGTH];
    char date[DATE_LENGTH];
} DiaryEntry;

typedef struct {
    DiaryEntry entries[MAX_ENTRIES];
    int entryCount;
} DigitalDiary;

void initializeDiary(DigitalDiary *diary) {
    diary->entryCount = 0;
}

void addEntry(DigitalDiary *diary) {
    if (diary->entryCount >= MAX_ENTRIES) {
        printf("Diary is full! Cannot add more entries.\n");
        return;
    }

    printf("Enter title (Max %d characters): ", TITLE_LENGTH - 1);
    fgets(diary->entries[diary->entryCount].title, TITLE_LENGTH, stdin);
    diary->entries[diary->entryCount].title[strcspn(diary->entries[diary->entryCount].title, "\n")] = 0; // Remove newline

    printf("Enter content (Max %d characters): ", CONTENT_LENGTH - 1);
    fgets(diary->entries[diary->entryCount].content, CONTENT_LENGTH, stdin);
    diary->entries[diary->entryCount].content[strcspn(diary->entries[diary->entryCount].content, "\n")] = 0; // Remove newline

    time_t now = time(NULL);
    strftime(diary->entries[diary->entryCount].date, DATE_LENGTH, "%Y-%m-%d %H:%M:%S", localtime(&now));

    diary->entryCount++;
    printf("Entry added successfully!\n");
}

void viewEntries(const DigitalDiary *diary) {
    if (diary->entryCount == 0) {
        printf("No diary entries found.\n");
        return;
    }

    for (int i = 0; i < diary->entryCount; i++) {
        printf("\nEntry %d:\n", i + 1);
        printf("Title: %s\n", diary->entries[i].title);
        printf("Content: %s\n", diary->entries[i].content);
        printf("Date: %s\n", diary->entries[i].date);
    }
}

void searchEntry(const DigitalDiary *diary) {
    if (diary->entryCount == 0) {
        printf("No diary entries found.\n");
        return;
    }

    char searchTerm[TITLE_LENGTH];
    printf("Enter title to search for: ");
    fgets(searchTerm, TITLE_LENGTH, stdin);
    searchTerm[strcspn(searchTerm, "\n")] = 0; // Remove newline

    printf("Search Results:\n");
    int found = 0;
    for (int i = 0; i < diary->entryCount; i++) {
        if (strstr(diary->entries[i].title, searchTerm) != NULL) {
            printf("\nEntry %d:\n", i + 1);
            printf("Title: %s\n", diary->entries[i].title);
            printf("Content: %s\n", diary->entries[i].content);
            printf("Date: %s\n", diary->entries[i].date);
            found = 1;
        }
    }
    if (!found) {
        printf("No entries found with the title containing '%s'.\n", searchTerm);
    }
}

void deleteEntry(DigitalDiary *diary) {
    if (diary->entryCount == 0) {
        printf("No diary entries to delete.\n");
        return;
    }

    int entryIndex;
    printf("Enter entry number to delete (1-%d): ", diary->entryCount);
    scanf("%d", &entryIndex);
    getchar(); // Consume newline character left from scanf

    if (entryIndex < 1 || entryIndex > diary->entryCount) {
        printf("Invalid entry number!\n");
        return;
    }

    for (int i = entryIndex - 1; i < diary->entryCount - 1; i++) {
        diary->entries[i] = diary->entries[i + 1];
    }
    diary->entryCount--;
    printf("Entry deleted successfully!\n");
}

void displayMenu() {
    printf("\n=== Futuristic Digital Diary ===\n");
    printf("1. Add Entry\n");
    printf("2. View Entries\n");
    printf("3. Search Entry\n");
    printf("4. Delete Entry\n");
    printf("5. Exit\n");
    printf("Choose an option: ");
}

int main() {
    DigitalDiary diary;
    initializeDiary(&diary);

    int choice;
    do {
        displayMenu();
        scanf("%d", &choice);
        getchar(); // Consume newline character left from scanf

        switch (choice) {
            case 1:
                addEntry(&diary);
                break;
            case 2:
                viewEntries(&diary);
                break;
            case 3:
                searchEntry(&diary);
                break;
            case 4:
                deleteEntry(&diary);
                break;
            case 5:
                printf("Exiting the futuristic digital diary. Goodbye!\n");
                break;
            default:
                printf("Invalid choice! Please select again.\n");
        }
    } while (choice != 5);

    return 0;
}