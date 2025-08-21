//GPT-4o-mini DATASET v1.0 Category: Digital Diary ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ENTRIES 100
#define ENTRY_LENGTH 256
#define FILENAME "diary_entries.txt"

typedef struct {
    char entries[MAX_ENTRIES][ENTRY_LENGTH];
    int count;
} Diary;

void loadEntries(Diary *diary);
void saveEntries(Diary *diary);
void addEntry(Diary *diary);
void viewEntries(Diary *diary);
void deleteEntry(Diary *diary);
void displayMenu();
void clearScreen();

int main() {
    Diary diary;
    diary.count = 0;

    loadEntries(&diary);

    int choice;
    do {
        clearScreen();
        displayMenu();
        printf("Enter your choice: ");
        scanf("%d", &choice);
        getchar(); // Clear newline character from input buffer

        switch(choice) {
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
                saveEntries(&diary);
                printf("Exiting the diary. Your entries are saved. Goodbye!\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
                break;
        }
        if (choice != 4) {
            printf("Press Enter to continue...");
            getchar();
        }
    } while (choice != 4);

    return 0;
}

void loadEntries(Diary *diary) {
    FILE *file = fopen(FILENAME, "r");
    if (file) {
        while (fgets(diary->entries[diary->count], ENTRY_LENGTH, file) && diary->count < MAX_ENTRIES) {
            diary->count++;
        }
        fclose(file);
    }
}

void saveEntries(Diary *diary) {
    FILE *file = fopen(FILENAME, "w");
    if (file) {
        for (int i = 0; i < diary->count; i++) {
            fprintf(file, "%s", diary->entries[i]);
        }
        fclose(file);
    } else {
        printf("Error saving entries!\n");
    }
}

void addEntry(Diary *diary) {
    if (diary->count < MAX_ENTRIES) {
        printf("Enter your diary entry: ");
        fgets(diary->entries[diary->count], ENTRY_LENGTH, stdin);
        diary->count++;
    } else {
        printf("Diary is full! Cannot add more entries.\n");
    }
}

void viewEntries(Diary *diary) {
    clearScreen();
    printf("Your Diary Entries:\n");
    for (int i = 0; i < diary->count; i++) {
        printf("%d: %s", i + 1, diary->entries[i]);
    }
    printf("\n");
}

void deleteEntry(Diary *diary) {
    if (diary->count == 0) {
        printf("Your diary is empty. Nothing to delete.\n");
        return;
    }

    int entryNumber;
    viewEntries(diary);
    printf("Enter the number of the entry to delete: ");
    scanf("%d", &entryNumber);
    getchar(); // Clear newline character

    if (entryNumber < 1 || entryNumber > diary->count) {
        printf("Invalid entry number.\n");
        return;
    }

    for (int i = entryNumber - 1; i < diary->count - 1; i++) {
        strcpy(diary->entries[i], diary->entries[i + 1]);
    }
    diary->count--;
    printf("Entry %d deleted successfully!\n", entryNumber);
}

void displayMenu() {
    printf("===== Digital Diary =====\n");
    printf("1. Add Diary Entry\n");
    printf("2. View Diary Entries\n");
    printf("3. Delete Diary Entry\n");
    printf("4. Save and Exit\n");
    printf("=========================\n");
}

void clearScreen() {
    printf("\033[H\033[J"); // ANSI escape code to clear screen
}