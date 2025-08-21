//GPT-4o-mini DATASET v1.0 Category: Digital Diary ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define DIARY_SIZE 100
#define ENTRY_SIZE 256

typedef struct {
    char entries[DIARY_SIZE][ENTRY_SIZE]; // Store diary entries
    int count; // Count of entries
} Diary;

void initializeDiary(Diary* diary) {
    diary->count = 0; // Start with 0 entries
}

void addEntry(Diary* diary) {
    if (diary->count < DIARY_SIZE) {
        printf("\nEnter your diary entry (max %d characters): ", ENTRY_SIZE - 1);
        getchar(); // Clear keyboard buffer
        fgets(diary->entries[diary->count], ENTRY_SIZE, stdin);
        diary->entries[diary->count][strcspn(diary->entries[diary->count], "\n")] = 0; // Remove newline
        diary->count++;
        printf("🎉 Your entry has been added. Total entries: %d\n", diary->count);
    } else {
        printf("🛑 Sorry, your diary is full! Consider deleting older entries.\n");
    }
}

void displayEntries(Diary* diary) {
    if (diary->count == 0) {
        printf("📖 Your diary is empty! Write something cheerful!\n");
    } else {
        printf("\nYour Diary Entries:\n");
        for (int i = 0; i < diary->count; i++) {
            printf("%d. %s\n", i + 1, diary->entries[i]);
        }
    }
}

void deleteEntry(Diary* diary) {
    if (diary->count == 0) {
        printf("📖 Your diary is empty! Nothing to delete!\n");
        return;
    }
    int entryNumber;
    printf("Enter the entry number to delete (1 to %d): ", diary->count);
    scanf("%d", &entryNumber);
    if (entryNumber < 1 || entryNumber > diary->count) {
        printf("🚫 Invalid entry number! Please try again.\n");
        return;
    }
    for (int i = entryNumber - 1; i < diary->count - 1; i++) {
        strcpy(diary->entries[i], diary->entries[i + 1]); // Shift entries left
    }
    diary->count--;
    printf("🗑️ Entry %d has been deleted. Total entries: %d\n", entryNumber, diary->count);
}

int main() {
    Diary myDiary;
    initializeDiary(&myDiary);
    int choice;
    
    printf("🌼 Welcome to Your Cheerful Digital Diary! 🌼\n");

    do {
        printf("\nChoose an option:\n");
        printf("1. Add Entry\n");
        printf("2. Display Entries\n");
        printf("3. Delete Entry\n");
        printf("4. Exit\n");
        printf("Your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addEntry(&myDiary);
                break;
                
            case 2:
                displayEntries(&myDiary);
                break;
                
            case 3:
                deleteEntry(&myDiary);
                break;
                
            case 4:
                printf("🌈 Thank you for using the Digital Diary! Until next time! 🌈\n");
                break;
                
            default:
                printf("❌ Invalid option! Please select 1, 2, 3, or 4.\n");
                break;
        }
    } while (choice != 4);

    return 0;
}