//GPT-4o-mini DATASET v1.0 Category: Digital Diary ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ENTRIES 100
#define MAX_LENGTH 256

typedef struct {
    char entries[MAX_ENTRIES][MAX_LENGTH];
    int count;
} Diary;

// Function prototypes
void addEntry(Diary *diary);
void viewEntries(Diary *diary);
void deleteEntry(Diary *diary);
void displayMenu();
void clearInputBuffer();

int main() {
    Diary diary;
    diary.count = 0;
    int choice;

    while (1) {
        displayMenu();
        scanf("%d", &choice);
        clearInputBuffer();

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
                printf("Exiting the diary. Stay organized!\n");
                return 0;
            default:
                printf("Invalid option. Please choose again.\n");
        }
    }
}

void displayMenu() {
    printf("\n");
    printf("=== Digital Diary ===\n");
    printf("1. Add Entry\n");
    printf("2. View Entries\n");
    printf("3. Delete Entry\n");
    printf("4. Exit\n");
    printf("Choose an option (1-4): ");
}

void addEntry(Diary *diary) {
    if (diary->count >= MAX_ENTRIES) {
        printf("Diary is full! Can't add more entries.\n");
        return;
    }
    printf("Enter your diary entry: ");
    fgets(diary->entries[diary->count], MAX_LENGTH, stdin);
    diary->entries[diary->count][strcspn(diary->entries[diary->count], "\n")] = 0; // Remove newline
    diary->count++;
    printf("Entry added successfully!\n");
}

void viewEntries(Diary *diary) {
    if (diary->count == 0) {
        printf("No entries in the diary yet.\n");
        return;
    }
    printf("=== Your Diary Entries ===\n");
    for (int i = 0; i < diary->count; i++) {
        printf("%d: %s\n", i + 1, diary->entries[i]);
    }
}

void deleteEntry(Diary *diary) {
    if (diary->count == 0) {
        printf("No entries to delete.\n");
        return;
    }
    viewEntries(diary);
    printf("Enter the entry number to delete: ");
    int entryNumber;
    scanf("%d", &entryNumber);
    clearInputBuffer();

    if (entryNumber < 1 || entryNumber > diary->count) {
        printf("Invalid entry number.\n");
        return;
    }

    for (int i = entryNumber - 1; i < diary->count - 1; i++) {
        strcpy(diary->entries[i], diary->entries[i + 1]);
    }
    diary->count--;
    printf("Entry deleted successfully!\n");
}

void clearInputBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}