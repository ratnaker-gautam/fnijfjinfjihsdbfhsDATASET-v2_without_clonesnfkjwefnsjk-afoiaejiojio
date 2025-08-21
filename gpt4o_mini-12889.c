//GPT-4o-mini DATASET v1.0 Category: Digital Diary ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ENTRIES 100
#define MAX_LENGTH 256

typedef struct {
    char date[11];
    char content[MAX_LENGTH];
} DiaryEntry;

typedef struct {
    DiaryEntry entries[MAX_ENTRIES];
    int entry_count;
} Diary;

void initializeDiary(Diary* diary) {
    diary->entry_count = 0;
}

void getCurrentDate(char* buffer) {
    time_t t = time(NULL);
    struct tm tm = *localtime(&t);
    sprintf(buffer, "%04d-%02d-%02d", tm.tm_year + 1900, tm.tm_mon + 1, tm.tm_mday);
}

void addEntry(Diary* diary) {
    if (diary->entry_count >= MAX_ENTRIES) {
        printf("Diary is full! Cannot add more entries.\n");
        return;
    }
    
    char date[11];
    getCurrentDate(date);
    strcpy(diary->entries[diary->entry_count].date, date);
    
    printf("Enter your diary entry (max %d characters): ", MAX_LENGTH-1);
    fgets(diary->entries[diary->entry_count].content, MAX_LENGTH, stdin);
    
    // Remove newline character from the end of entry
    diary->entries[diary->entry_count].content[strcspn(diary->entries[diary->entry_count].content, "\n")] = '\0';
    
    diary->entry_count++;
    printf("Entry added successfully!\n");
}

void viewEntries(Diary* diary) {
    if (diary->entry_count == 0) {
        printf("No entries to display.\n");
        return;
    }
    
    for (int i = 0; i < diary->entry_count; i++) {
        printf("Date: %s\n", diary->entries[i].date);
        printf("Entry: %s\n", diary->entries[i].content);
        printf("----------------------------\n");
    }
}

void saveDiary(Diary* diary) {
    FILE* file = fopen("diary.txt", "w");
    if (file == NULL) {
        printf("Failed to save the diary.\n");
        return;
    }
    
    for (int i = 0; i < diary->entry_count; i++) {
        fprintf(file, "%s\n%s\n", diary->entries[i].date, diary->entries[i].content);
    }
    fclose(file);
    printf("Diary saved successfully to diary.txt!\n");
}

void loadDiary(Diary* diary) {
    FILE* file = fopen("diary.txt", "r");
    if (file == NULL) {
        printf("No saved diary found.\n");
        return;
    }
    
    while(fscanf(file, "%10s\n%255[^\n]\n", diary->entries[diary->entry_count].date, diary->entries[diary->entry_count].content) == 2) {
        diary->entry_count++;
        if (diary->entry_count >= MAX_ENTRIES) break;
    }
    fclose(file);
    printf("Diary loaded successfully from diary.txt!\n");
}

void displayMenu() {
    printf("\n=== Digital Diary ===\n");
    printf("1. Add Entry\n");
    printf("2. View Entries\n");
    printf("3. Save Diary\n");
    printf("4. Load Diary\n");
    printf("5. Exit\n");
    printf("=====================\n");
    printf("Choose an option: ");
}

int main() {
    Diary diary;
    initializeDiary(&diary);
    
    loadDiary(&diary);
    
    int choice = 0;
    while (1) {
        displayMenu();
        scanf("%d", &choice);
        getchar(); // Capture the newline character after the number input

        switch (choice) {
            case 1:
                addEntry(&diary);
                break;
            case 2:
                viewEntries(&diary);
                break;
            case 3:
                saveDiary(&diary);
                break;
            case 4:
                loadDiary(&diary);
                break;
            case 5:
                printf("Exiting... Goodbye!\n");
                return 0;
            default:
                printf("Invalid choice. Please try again.\n");
                break;
        }
    }

    return 0;
}