//GPT-4o-mini DATASET v1.0 Category: Digital Diary ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ENTRIES 100
#define MAX_LENGTH 256

typedef struct {
    char entry[MAX_LENGTH];
} DiaryEntry;

typedef struct {
    DiaryEntry entries[MAX_ENTRIES];
    int count;
} Diary;

void initializeDiary(Diary* diary) {
    diary->count = 0;
}

void addEntry(Diary* diary) {
    if (diary->count < MAX_ENTRIES) {
        printf("Enter your diary entry: ");
        fgets(diary->entries[diary->count].entry, MAX_LENGTH, stdin);
        diary->entries[diary->count].entry[strcspn(diary->entries[diary->count].entry, "\n")] = 0; // Remove newline
        diary->count++;
        printf("Diary entry added successfully!\n");
    } else {
        printf("Diary is full! You cannot add more entries.\n");
    }
}

void viewEntries(Diary* diary) {
    if (diary->count == 0) {
        printf("Your diary is empty! Add some entries first.\n");
    } else {
        printf("\n--- Your Diary Entries ---\n");
        for (int i = 0; i < diary->count; i++) {
            printf("Entry %d: %s\n", i + 1, diary->entries[i].entry);
        }
    }
}

void deleteEntry(Diary* diary) {
    if (diary->count == 0) {
        printf("Your diary is empty! Nothing to delete.\n");
        return;
    }

    int entryNumber;
    printf("Enter the entry number to delete (1 to %d): ", diary->count);
    scanf("%d", &entryNumber);
    getchar(); // Consume newline left by scanf

    if (entryNumber < 1 || entryNumber > diary->count) {
        printf("Invalid entry number! Please try again.\n");
    } else {
        for (int i = entryNumber - 1; i < diary->count - 1; i++) {
            diary->entries[i] = diary->entries[i + 1];
        }
        diary->count--;
        printf("Diary entry %d deleted successfully!\n", entryNumber);
    }
}

void displayMenu() {
    printf("\n--- Welcome to Your Digital Diary! ---\n");
    printf("1. Add a diary entry\n");
    printf("2. View diary entries\n");
    printf("3. Delete a diary entry\n");
    printf("4. Exit\n");
    printf("--------------------------------------\n");
    printf("Choose an option: ");
}

int main() {
    Diary myDiary;
    initializeDiary(&myDiary);
    
    int choice;
    
    while (1) {
        displayMenu();
        scanf("%d", &choice);
        getchar(); // Consume newline left by scanf
        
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
                printf("Thank you for using the Digital Diary! Goodbye!\n");
                exit(0);
            default:
                printf("Invalid option! Please choose a number between 1 and 4.\n");
                break;
        }
    }
    
    return 0;
}