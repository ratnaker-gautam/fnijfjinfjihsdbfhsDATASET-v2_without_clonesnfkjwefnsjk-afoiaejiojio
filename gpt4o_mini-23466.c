//GPT-4o-mini DATASET v1.0 Category: Digital Diary ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ENTRIES 100
#define DATE_SIZE 11
#define ENTRY_SIZE 256

typedef struct {
    char date[DATE_SIZE];
    char entry[ENTRY_SIZE];
} DiaryEntry;

typedef struct {
    DiaryEntry entries[MAX_ENTRIES];
    int count;
} DigitalDiary;

void initializeDiary(DigitalDiary *diary) {
    diary->count = 0;
}

void addEntry(DigitalDiary *diary) {
    if (diary->count >= MAX_ENTRIES) {
        printf("Diary is full! Cannot add more entries.\n");
        return;
    }
    
    time_t t = time(NULL);
    struct tm tm = *localtime(&t);
    
    sprintf(diary->entries[diary->count].date, "%02d-%02d-%04d", tm.tm_mday, tm.tm_mon + 1, tm.tm_year + 1900);
    
    printf("Enter your diary entry: ");
    getchar(); // to clear buffer
    fgets(diary->entries[diary->count].entry, ENTRY_SIZE, stdin);
    diary->entries[diary->count].entry[strcspn(diary->entries[diary->count].entry, "\n")] = 0; // remove newline
    
    diary->count++;
    printf("Entry added on date %s.\n", diary->entries[diary->count - 1].date);
}

void viewEntries(DigitalDiary *diary) {
    if (diary->count == 0) {
        printf("No entries in the diary!\n");
        return;
    }
    
    printf("Your Diary Entries:\n");
    for (int i = 0; i < diary->count; i++) {
        printf("Date: %s\n", diary->entries[i].date);
        printf("Entry: %s\n", diary->entries[i].entry);
        printf("---\n");
    }
}

void deleteEntry(DigitalDiary *diary) {
    int index;
    printf("Enter the index of the entry you want to delete (0 to %d): ", diary->count - 1);
    scanf("%d", &index);
    
    if (index < 0 || index >= diary->count) {
        printf("Invalid index!\n");
    } else {
        for (int i = index; i < diary->count - 1; i++) {
            diary->entries[i] = diary->entries[i + 1];
        }
        
        diary->count--;
        printf("Entry deleted successfully!\n");
    }
}

void saveDiary(DigitalDiary *diary) {
    FILE *file = fopen("diary.txt", "w");
    if (file == NULL) {
        printf("Error opening diary file for writing!\n");
        return;
    }
    
    for (int i = 0; i < diary->count; i++) {
        fprintf(file, "%s\n%s\n", diary->entries[i].date, diary->entries[i].entry);
    }
    
    fclose(file);
    printf("Diary saved successfully!\n");
}

void loadDiary(DigitalDiary *diary) {
    FILE *file = fopen("diary.txt", "r");
    if (file == NULL) {
        printf("No existing diary found. Starting a new one.\n");
        return;
    }
    
    while (!feof(file) && diary->count < MAX_ENTRIES) {
        fgets(diary->entries[diary->count].date, DATE_SIZE, file);
        diary->entries[diary->count].date[strcspn(diary->entries[diary->count].date, "\n")] = 0; // remove newline
        
        fgets(diary->entries[diary->count].entry, ENTRY_SIZE, file);
        diary->entries[diary->count].entry[strcspn(diary->entries[diary->count].entry, "\n")] = 0; // remove newline
        
        diary->count++;
    }
    
    fclose(file);
    printf("Existing entries loaded into the diary.\n");
}

void displayMenu() {
    printf("\nDigital Diary Menu:\n");
    printf("1. Add Entry\n");
    printf("2. View Entries\n");
    printf("3. Delete Entry\n");
    printf("4. Save Diary\n");
    printf("5. Load Diary\n");
    printf("6. Exit\n");
}

int main() {
    DigitalDiary diary;
    initializeDiary(&diary);
    loadDiary(&diary);
    
    int choice;
    while (1) {
        displayMenu();
        printf("Enter your choice: ");
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                addEntry(&diary);
                break;
            case 2:
                viewEntries(&diary);
                break;
            case 3:
                deleteEntry(&diary);
                break;
            case 4:
                saveDiary(&diary);
                break;
            case 5:
                loadDiary(&diary);
                break;
            case 6:
                printf("Exiting the diary. Goodbye!\n");
                exit(0);
            default:
                printf("Invalid choice! Please try again.\n");
        }
    }
    return 0;
}