//GPT-4o-mini DATASET v1.0 Category: Digital Diary ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_ENTRIES 100
#define MAX_TITLE_LENGTH 100
#define MAX_CONTENT_LENGTH 1000
#define DATE_LENGTH 11 // Format: YYYY-MM-DD

typedef struct {
    char title[MAX_TITLE_LENGTH];
    char content[MAX_CONTENT_LENGTH];
    char date[DATE_LENGTH];
} Entry;

typedef struct {
    Entry entries[MAX_ENTRIES];
    int entryCount;
} Diary;

void initializeDiary(Diary *diary) {
    diary->entryCount = 0;
}

void getCurrentDate(char *buffer) {
    time_t t = time(NULL);
    struct tm tm = *localtime(&t);
    sprintf(buffer, "%04d-%02d-%02d", tm.tm_year + 1900, tm.tm_mon + 1, tm.tm_mday);
}

void addEntry(Diary *diary) {
    if (diary->entryCount >= MAX_ENTRIES) {
        printf("Diary is full! Can't add more entries.\n");
        return;
    }

    Entry *newEntry = &diary->entries[diary->entryCount];
    printf("Enter diary entry title: ");
    getchar(); // To consume the newline character from previous input
    fgets(newEntry->title, MAX_TITLE_LENGTH, stdin);
    newEntry->title[strcspn(newEntry->title, "\n")] = 0; // Remove newline
    
    printf("Enter diary entry content: ");
    fgets(newEntry->content, MAX_CONTENT_LENGTH, stdin);
    newEntry->content[strcspn(newEntry->content, "\n")] = 0; // Remove newline

    getCurrentDate(newEntry->date);
    diary->entryCount++;
    printf("Entry added successfully!\n");
}

void viewEntries(Diary *diary) {
    if (diary->entryCount == 0) {
        printf("No entries in the diary yet.\n");
        return;
    }

    for (int i = 0; i < diary->entryCount; i++) {
        printf("\nEntry %d:\n", i + 1);
        printf("Title: %s\n", diary->entries[i].title);
        printf("Content: %s\n", diary->entries[i].content);
        printf("Date: %s\n", diary->entries[i].date);
    }
}

void deleteEntry(Diary *diary) {
    if (diary->entryCount == 0) {
        printf("No entries to delete.\n");
        return;
    }

    int entryNumber;
    printf("Enter the entry number to delete: ");
    scanf("%d", &entryNumber);

    if (entryNumber < 1 || entryNumber > diary->entryCount) {
        printf("Invalid entry number.\n");
        return;
    }

    for (int i = entryNumber - 1; i < diary->entryCount - 1; i++) {
        diary->entries[i] = diary->entries[i + 1];
    }
    diary->entryCount--;
    printf("Entry deleted successfully!\n");
}

void saveDiaryToFile(Diary *diary, const char *filename) {
    FILE *file = fopen(filename, "wb");
    if (!file) {
        printf("Unable to save diary to file.\n");
        return;
    }
    
    fwrite(diary, sizeof(Diary), 1, file);
    fclose(file);
    printf("Diary saved to %s\n", filename);
}

void loadDiaryFromFile(Diary *diary, const char *filename) {
    FILE *file = fopen(filename, "rb");
    if (!file) {
        printf("No saved diary found.\n");
        return;
    }

    fread(diary, sizeof(Diary), 1, file);
    fclose(file);
    printf("Diary loaded from %s\n", filename);
}

void displayMenu() {
    printf("\n--- Digital Diary Menu ---\n");
    printf("1. Add Entry\n");
    printf("2. View Entries\n");
    printf("3. Delete Entry\n");
    printf("4. Save Diary\n");
    printf("5. Load Diary\n");
    printf("0. Exit\n");
}

int main() {
    Diary myDiary;
    initializeDiary(&myDiary);
    int choice;
    const char *filename = "diary.dat";

    do {
        displayMenu();
        printf("Choose an option: ");
        scanf("%d", &choice);
        
        switch(choice) {
            case 1:
                addEntry(&myDiary);
                break;
            case 2:
                viewEntries(&myDiary);
                break;
            case 3:
                deleteEntry(&myDiary);
                break;
            case 4:
                saveDiaryToFile(&myDiary, filename);
                break;
            case 5:
                loadDiaryFromFile(&myDiary, filename);
                break;
            case 0:
                printf("Exiting the diary. Goodbye!\n");
                break;
            default:
                printf("Invalid option. Please try again.\n");
        }
    } while (choice != 0);

    return 0;
}