//GPT-4o-mini DATASET v1.0 Category: Digital Diary ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ENTRIES 100
#define ENTRY_LENGTH 256

typedef struct {
    char entries[MAX_ENTRIES][ENTRY_LENGTH];
    int count;
} Diary;

void initializeDiary(Diary *diary);
void addEntry(Diary *diary);
void viewEntries(const Diary *diary);
void deleteEntry(Diary *diary);
void saveDiaryToFile(const Diary *diary);
void loadDiaryFromFile(Diary *diary);
void displayMenu();

int main() {
    Diary diary;
    initializeDiary(&diary);
    loadDiaryFromFile(&diary);

    int choice;
    do {
        displayMenu();
        printf("Choose an option: ");
        scanf("%d", &choice);
        getchar(); // Consume newline character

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
                saveDiaryToFile(&diary);
                printf("Diary saved successfully.\n");
                break;
            case 5:
                printf("Exiting the diary. Goodbye!\n");
                break;
            default:
                printf("Invalid option. Please try again.\n");
        }
    } while (choice != 5);
    
    return 0;
}

void initializeDiary(Diary *diary) {
    diary->count = 0;
}

void addEntry(Diary *diary) {
    if (diary->count >= MAX_ENTRIES) {
        printf("Diary is full. Cannot add more entries.\n");
        return;
    }
    printf("Enter your diary entry: ");
    fgets(diary->entries[diary->count], ENTRY_LENGTH, stdin);
    diary->entries[diary->count][strcspn(diary->entries[diary->count], "\n")] = 0; // Remove newline
    diary->count++;
    printf("Entry added successfully!\n");
}

void viewEntries(const Diary *diary) {
    if (diary->count == 0) {
        printf("No entries in the diary.\n");
        return;
    }
    printf("Your Diary Entries:\n");
    for (int i = 0; i < diary->count; i++) {
        printf("%d: %s\n", i + 1, diary->entries[i]);
    }
}

void deleteEntry(Diary *diary) {
    if (diary->count == 0) {
        printf("No entries to delete.\n");
        return;
    }
    int entryNumber;
    printf("Enter the entry number to delete: ");
    scanf("%d", &entryNumber);
    getchar(); // Consume newline character

    if (entryNumber <= 0 || entryNumber > diary->count) {
        printf("Invalid entry number.\n");
        return;
    }

    for (int i = entryNumber - 1; i < diary->count - 1; i++) {
        strcpy(diary->entries[i], diary->entries[i + 1]);
    }
    diary->count--;
    printf("Entry deleted successfully!\n");
}

void saveDiaryToFile(const Diary *diary) {
    FILE *file = fopen("diary_entries.txt", "w");
    if (file == NULL) {
        printf("Error opening file for writing.\n");
        return;
    }
    for (int i = 0; i < diary->count; i++) {
        fprintf(file, "%s\n", diary->entries[i]);
    }
    fclose(file);
}

void loadDiaryFromFile(Diary *diary) {
    FILE *file = fopen("diary_entries.txt", "r");
    if (file == NULL) {
        printf("No previous diary found. Starting new diary.\n");
        return;
    }

    while (fgets(diary->entries[diary->count], ENTRY_LENGTH, file) && diary->count < MAX_ENTRIES) {
        diary->entries[diary->count][strcspn(diary->entries[diary->count], "\n")] = 0; // Remove newline
        diary->count++;
    }
    fclose(file);
}

void displayMenu() {
    printf("\n=== Digital Diary Menu ===\n");
    printf("1. Add Entry\n");
    printf("2. View Entries\n");
    printf("3. Delete Entry\n");
    printf("4. Save Diary\n");
    printf("5. Exit\n");
}