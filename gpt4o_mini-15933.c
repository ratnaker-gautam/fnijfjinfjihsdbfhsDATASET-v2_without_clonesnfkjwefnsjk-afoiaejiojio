//GPT-4o-mini DATASET v1.0 Category: Digital Diary ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ENTRIES 100
#define MAX_LENGTH 1000
#define DATE_LENGTH 20

typedef struct {
    char date[DATE_LENGTH];
    char entry[MAX_LENGTH];
} DiaryEntry;

typedef struct {
    DiaryEntry entries[MAX_ENTRIES];
    int count;
} Diary;

void initDiary(Diary *diary) {
    diary->count = 0;
}

void getCurrentDate(char *dateBuffer) {
    time_t t = time(NULL);
    struct tm tm = *localtime(&t);
    sprintf(dateBuffer, "%04d-%02d-%02d", tm.tm_year + 1900, tm.tm_mon + 1, tm.tm_mday);
}

void addEntry(Diary *diary) {
    if (diary->count >= MAX_ENTRIES) {
        printf("Diary is full! Cannot add more entries.\n");
        return;
    }
    char date[DATE_LENGTH];
    getCurrentDate(date);
    strncpy(diary->entries[diary->count].date, date, DATE_LENGTH);
    
    printf("Enter your diary entry (max %d characters): \n", MAX_LENGTH);
    getchar(); // To consume newline character
    fgets(diary->entries[diary->count].entry, MAX_LENGTH, stdin);
    diary->entries[diary->count].entry[strcspn(diary->entries[diary->count].entry, "\n")] = 0; // Remove newline
    diary->count++;
    
    printf("Entry added on date: %s\n", date);
}

void displayEntries(const Diary *diary) {
    if (diary->count == 0) {
        printf("No entries in the diary yet.\n");
        return;
    }
    for (int i = 0; i < diary->count; i++) {
        printf("Date: %s\n", diary->entries[i].date);
        printf("Entry: %s\n", diary->entries[i].entry);
        printf("--------------------\n");
    }
}

void deleteEntry(Diary *diary) {
    if (diary->count == 0) {
        printf("No entries to delete.\n");
        return;
    }
    
    printf("Select the entry number to delete (1 to %d): ", diary->count);
    int entryNumber;
    scanf("%d", &entryNumber);
    
    if (entryNumber < 1 || entryNumber > diary->count) {
        printf("Invalid entry number.\n");
        return;
    }
    
    for (int i = entryNumber - 1; i < diary->count - 1; i++) {
        diary->entries[i] = diary->entries[i + 1];
    }
    
    diary->count--;
    printf("Entry %d deleted successfully.\n", entryNumber);
}

void menu() {
    printf("\n--- Digital Diary Menu ---\n");
    printf("1. Add Entry\n");
    printf("2. Display Entries\n");
    printf("3. Delete Entry\n");
    printf("4. Exit\n");
    printf("--------------------\n");
}

int main() {
    Diary diary;
    initDiary(&diary);
    
    while (1) {
        menu();
        
        int choice;
        printf("Choose an option: ");
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                addEntry(&diary);
                break;
            case 2:
                displayEntries(&diary);
                break;
            case 3:
                deleteEntry(&diary);
                break;
            case 4:
                printf("Exiting the Digital Diary. Goodbye!\n");
                return 0;
            default:
                printf("Invalid choice! Please choose again.\n");
        }
    }
    
    return 0;
}