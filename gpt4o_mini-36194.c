//GPT-4o-mini DATASET v1.0 Category: Digital Diary ; Style: ultraprecise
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
    time_t timestamp;
} DiaryEntry;

void addEntry(DiaryEntry diary[], int *entryCount);
void viewEntries(DiaryEntry diary[], int entryCount);
void saveEntries(DiaryEntry diary[], int entryCount);
void loadEntries(DiaryEntry diary[], int *entryCount);
void displayMenu();

int main() {
    DiaryEntry diary[MAX_ENTRIES];
    int entryCount = 0;
    loadEntries(diary, &entryCount);
    
    int choice;
    do {
        displayMenu();
        printf("Select an option: ");
        scanf("%d", &choice);
        getchar(); // Consume the newline character after the integer input

        switch (choice) {
            case 1:
                addEntry(diary, &entryCount);
                break;
            case 2:
                viewEntries(diary, entryCount);
                break;
            case 3:
                saveEntries(diary, entryCount);
                break;
            case 4:
                printf("Exiting the diary. Goodbye!\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 4);
    
    return 0;
}

void addEntry(DiaryEntry diary[], int *entryCount) {
    if (*entryCount >= MAX_ENTRIES) {
        printf("Diary is full! Cannot add more entries.\n");
        return;
    }

    DiaryEntry newEntry;
    printf("Enter title (max %d characters): ", MAX_TITLE_LENGTH - 1);
    fgets(newEntry.title, MAX_TITLE_LENGTH, stdin);
    newEntry.title[strcspn(newEntry.title, "\n")] = 0; // Remove newline

    printf("Enter content (max %d characters): ", MAX_CONTENT_LENGTH - 1);
    fgets(newEntry.content, MAX_CONTENT_LENGTH, stdin);
    newEntry.content[strcspn(newEntry.content, "\n")] = 0; // Remove newline

    newEntry.timestamp = time(NULL);
    diary[*entryCount] = newEntry;
    (*entryCount)++;
    printf("Entry added successfully!\n");
}

void viewEntries(DiaryEntry diary[], int entryCount) {
    if (entryCount == 0) {
        printf("No entries found.\n");
        return;
    }

    for (int i = 0; i < entryCount; i++) {
        char timeBuffer[26];
        struct tm *tm_info;

        tm_info = localtime(&diary[i].timestamp);
        strftime(timeBuffer, 26, "%Y-%m-%d %H:%M:%S", tm_info);

        printf("Entry %d:\n", i + 1);
        printf("Title: %s\n", diary[i].title);
        printf("Content: %s\n", diary[i].content);
        printf("Date & Time: %s\n\n", timeBuffer);
    }
}

void saveEntries(DiaryEntry diary[], int entryCount) {
    FILE *file = fopen("diary_entries.txt", "w");
    if (file == NULL) {
        printf("Error opening file for writing.\n");
        return;
    }

    for (int i = 0; i < entryCount; i++) {
        fprintf(file, "%s\n%s\n%ld\n", diary[i].title, diary[i].content, diary[i].timestamp);
    }
    fclose(file);
    printf("Entries saved successfully!\n");
}

void loadEntries(DiaryEntry diary[], int *entryCount) {
    FILE *file = fopen("diary_entries.txt", "r");
    if (file == NULL) {
        printf("No diary entries found. Starting fresh.\n");
        *entryCount = 0;
        return;
    }

    while (fscanf(file, "%49[^\n]\n%499[^\n]\n%ld\n", diary[*entryCount].title, diary[*entryCount].content, &diary[*entryCount].timestamp) == 3) {
        (*entryCount)++;
        if (*entryCount >= MAX_ENTRIES) {
            printf("Reached maximum number of entries. Some entries may have been skipped.\n");
            break;
        }
    }
    fclose(file);
    printf("Entries loaded successfully!\n");
}

void displayMenu() {
    printf("\n--- Digital Diary Menu ---\n");
    printf("1. Add Entry\n");
    printf("2. View Entries\n");
    printf("3. Save Entries\n");
    printf("4. Exit\n");
}