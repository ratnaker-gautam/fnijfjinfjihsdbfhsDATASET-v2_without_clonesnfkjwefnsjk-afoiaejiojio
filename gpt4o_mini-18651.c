//GPT-4o-mini DATASET v1.0 Category: Digital Diary ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define MAX_ENTRIES 100
#define ENTRY_SIZE 256

typedef struct {
    char date[20];
    char entry[ENTRY_SIZE];
} DiaryEntry;

typedef struct {
    DiaryEntry entries[MAX_ENTRIES];
    int count;
} Diary;

void initializeDiary(Diary *diary) {
    diary->count = 0;
}

void getCurrentDate(char *buffer, size_t size) {
    time_t t = time(NULL);
    struct tm tm = *localtime(&t);
    snprintf(buffer, size, "%04d-%02d-%02d", tm.tm_year + 1900, tm.tm_mon + 1, tm.tm_mday);
}

void addEntry(Diary *diary) {
    if (diary->count >= MAX_ENTRIES) {
        printf("Diary is full. Unable to add more entries.\n");
        return;
    }
    
    char date[20];
    getCurrentDate(date, sizeof(date));
    
    printf("Enter your diary entry:\n");
    getchar(); // to clear newline
    fgets(diary->entries[diary->count].entry, ENTRY_SIZE, stdin);
    diary->entries[diary->count].entry[strcspn(diary->entries[diary->count].entry, "\n")] = 0; // remove newline
    
    strcpy(diary->entries[diary->count].date, date);
    diary->count++;
    
    printf("Entry added on %s.\n", date);
}

void viewEntries(Diary *diary) {
    if (diary->count == 0) {
        printf("No diary entries found.\n");
        return;
    }
    
    printf("\nYour Diary Entries:\n");
    for (int i = 0; i < diary->count; i++) {
        printf("[%d] %s: %s\n", i + 1, diary->entries[i].date, diary->entries[i].entry);
    }
}

void saveDiaryToFile(Diary *diary) {
    FILE *file = fopen("my_diary.txt", "w");
    if (file == NULL) {
        printf("Error opening file for writing.\n");
        return;
    }
    
    for (int i = 0; i < diary->count; i++) {
        fprintf(file, "%s: %s\n", diary->entries[i].date, diary->entries[i].entry);
    }
    
    fclose(file);
    printf("Diary saved to file successfully.\n");
}

void loadDiaryFromFile(Diary *diary) {
    FILE *file = fopen("my_diary.txt", "r");
    if (file == NULL) {
        printf("No saved diary found. Starting fresh.\n");
        return;
    }
    
    while (fgets(diary->entries[diary->count].entry, ENTRY_SIZE, file) && diary->count < MAX_ENTRIES) {
        diary->entries[diary->count].entry[strcspn(diary->entries[diary->count].entry, "\n")] = 0; // remove newline
        sscanf(diary->entries[diary->count].entry, "%[^:]: %[^\n]", diary->entries[diary->count].date, diary->entries[diary->count].entry);
        diary->count++;
    }
    
    fclose(file);
    printf("Diary loaded from file successfully. You have %d entries.\n", diary->count);
}

int main() {
    Diary myDiary;
    initializeDiary(&myDiary);
    loadDiaryFromFile(&myDiary);
    
    int choice;
    do {
        printf("\n===== Digital Diary =====\n");
        printf("1. Add Entry\n");
        printf("2. View Entries\n");
        printf("3. Save Diary\n");
        printf("4. Exit\n");
        printf("Choose an option (1-4): ");
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                addEntry(&myDiary);
                break;
            case 2:
                viewEntries(&myDiary);
                break;
            case 3:
                saveDiaryToFile(&myDiary);
                break;
            case 4:
                printf("Exiting the diary. Have a great day!\n");
                break;
            default:
                printf("Invalid choice. Please enter a number between 1 and 4.\n");
                break;
        }
    } while (choice != 4);
    
    return 0;
}