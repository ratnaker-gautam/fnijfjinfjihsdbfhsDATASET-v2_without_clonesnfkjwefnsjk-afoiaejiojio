//GPT-4o-mini DATASET v1.0 Category: Digital Diary ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ENTRIES 100
#define ENTRY_SIZE 256

typedef struct {
    char entries[MAX_ENTRIES][ENTRY_SIZE];
    int count;
} Diary;

void initializeDiary(Diary *diary) {
    diary->count = 0;
}

void addEntry(Diary *diary) {
    if (diary->count < MAX_ENTRIES) {
        printf("Enter your diary entry: ");
        getchar(); // Clear the newline character from buffer
        fgets(diary->entries[diary->count], ENTRY_SIZE, stdin);
        diary->entries[diary->count][strcspn(diary->entries[diary->count], "\n")] = 0; // Remove trailing newline
        diary->count++;
        printf("Entry added successfully!\n");
    } else {
        printf("Diary is full! Can't add more entries.\n");
    }
}

void viewEntries(Diary *diary) {
    if (diary->count == 0) {
        printf("Your diary is empty!\n");
        return;
    }
    printf("\n--- Your Diary Entries ---\n");
    for (int i = 0; i < diary->count; i++) {
        printf("[%d]: %s\n", i + 1, diary->entries[i]);
    }
    printf("--------------------------\n");
}

void deleteEntry(Diary *diary) {
    if (diary->count == 0) {
        printf("Your diary is already empty!\n");
        return;
    }
    viewEntries(diary);
    
    int index;
    printf("Enter the entry number to delete: ");
    scanf("%d", &index);
    
    if (index < 1 || index > diary->count) {
        printf("Invalid entry number!\n");
        return;
    }
    
    for (int i = index - 1; i < diary->count - 1; i++) {
        strcpy(diary->entries[i], diary->entries[i + 1]);
    }
    diary->count--;
    printf("Entry deleted successfully!\n");
}

void displayMenu() {
    printf("\n--- Digital Diary ---\n");
    printf("1. Add Entry\n");
    printf("2. View Entries\n");
    printf("3. Delete Entry\n");
    printf("4. Exit\n");
}

int main() {
    Diary diary;
    initializeDiary(&diary);
    
    int choice;
    do {
        displayMenu();
        printf("Select an option: ");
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
                printf("Exiting diary. Goodbye!\n");
                break;
            default:
                printf("Invalid choice! Please select again.\n");
        }
    } while (choice != 4);
    
    return 0;
}