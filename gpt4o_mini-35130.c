//GPT-4o-mini DATASET v1.0 Category: Digital Diary ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ENTRIES 100
#define ENTRY_LENGTH 256

typedef struct {
    char entries[MAX_ENTRIES][ENTRY_LENGTH];
    int count;
} Diary;

void initializeDiary(Diary *diary) {
    diary->count = 0;
}

void addEntry(Diary *diary) {
    if (diary->count < MAX_ENTRIES) {
        printf("Enter your diary entry: ");
        getchar(); // clear input buffer
        fgets(diary->entries[diary->count], ENTRY_LENGTH, stdin);
        diary->entries[diary->count][strcspn(diary->entries[diary->count], "\n")] = 0; // remove newline
        diary->count++;
        printf("Entry added successfully!\n");
    } else {
        printf("Diary is full. Cannot add more entries.\n");
    }
}

void viewEntries(const Diary *diary) {
    if (diary->count == 0) {
        printf("No entries found!\n");
    } else {
        printf("Your Diary Entries:\n");
        for (int i = 0; i < diary->count; i++) {
            printf("%d: %s\n", i + 1, diary->entries[i]);
        }
    }
}

void deleteEntry(Diary *diary) {
    if (diary->count == 0) {
        printf("No entries to delete!\n");
        return;
    }
    
    int entryNum;
    printf("Enter the entry number to delete: ");
    scanf("%d", &entryNum);
    
    if (entryNum < 1 || entryNum > diary->count) {
        printf("Invalid entry number!\n");
        return;
    }

    // Shift entries down to remove the selected entry
    for (int i = entryNum - 1; i < diary->count - 1; i++) {
        strcpy(diary->entries[i], diary->entries[i + 1]);
    }
    diary->count--;
    printf("Entry %d deleted successfully!\n", entryNum);
}

void saveDiary(const Diary *diary) {
    FILE *file = fopen("diary.txt", "w");
    if (file == NULL) {
        printf("Error saving diary!\n");
        return;
    }
    for (int i = 0; i < diary->count; i++) {
        fprintf(file, "%s\n", diary->entries[i]);
    }
    fclose(file);
    printf("Diary saved successfully!\n");
}

void loadDiary(Diary *diary) {
    FILE *file = fopen("diary.txt", "r");
    if (file == NULL) {
        printf("No existing diary found. Starting a new one.\n");
        return;
    }
    
    while (fgets(diary->entries[diary->count], ENTRY_LENGTH, file) && diary->count < MAX_ENTRIES) {
        diary->entries[diary->count][strcspn(diary->entries[diary->count], "\n")] = 0; // remove newline
        diary->count++;
    }
    fclose(file);
    printf("Diary loaded successfully!\n");
}

void displayMenu() {
    printf("\n=== Digital Diary ===\n");
    printf("1. Add Entry\n");
    printf("2. View Entries\n");
    printf("3. Delete Entry\n");
    printf("4. Save Diary\n");
    printf("5. Load Diary\n");
    printf("6. Exit\n");
    printf("=====================\n");
}

int main() {
    Diary myDiary;
    initializeDiary(&myDiary);
    loadDiary(&myDiary);
    
    int choice;
    do {
        displayMenu();
        printf("Select an option (1-6): ");
        scanf("%d", &choice);

        switch (choice) {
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
                saveDiary(&myDiary);
                break;
            case 5:
                loadDiary(&myDiary);
                break;
            case 6:
                printf("Exiting the diary. Goodbye!\n");
                break;
            default:
                printf("Invalid option! Please try again.\n");
        }
    } while (choice != 6);

    return 0;
}