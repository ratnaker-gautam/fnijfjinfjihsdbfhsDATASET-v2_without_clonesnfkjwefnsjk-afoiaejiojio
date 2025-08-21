//GPT-4o-mini DATASET v1.0 Category: Digital Diary ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ENTRIES 100
#define ENTRY_LENGTH 256

typedef struct {
    char content[ENTRY_LENGTH];
    time_t timestamp;
} DiaryEntry;

typedef struct {
    DiaryEntry entries[MAX_ENTRIES];
    int count;
} DigitalDiary;

void initializeDiary(DigitalDiary* diary) {
    diary->count = 0;
}

void addEntry(DigitalDiary* diary) {
    if (diary->count >= MAX_ENTRIES) {
        printf("Diary is full. Cannot add more entries.\n");
        return;
    }

    printf("Enter your diary entry:\n");
    fgets(diary->entries[diary->count].content, ENTRY_LENGTH, stdin);
    diary->entries[diary->count].timestamp = time(NULL);
    diary->count++;
    printf("Entry added successfully!\n");
}

void viewEntries(DigitalDiary* diary) {
    if (diary->count == 0) {
        printf("No entries to display.\n");
        return;
    }

    printf("\nYour Diary Entries:\n");
    for (int i = 0; i < diary->count; i++) {
        printf("Entry %d (Date: %s): %s", i + 1, ctime(&diary->entries[i].timestamp), diary->entries[i].content);
    }
}

void deleteEntry(DigitalDiary* diary) {
    if (diary->count == 0) {
        printf("No entries to delete.\n");
        return;
    }

    viewEntries(diary);
    printf("Enter the index of the entry to delete (1 to %d): ", diary->count);
    int index;
    scanf("%d", &index);
    getchar();  // Consume newline character left in the buffer

    if (index < 1 || index > diary->count) {
        printf("Invalid index. No entry deleted.\n");
        return;
    }

    for (int i = index - 1; i < diary->count - 1; i++) {
        diary->entries[i] = diary->entries[i + 1];
    }
    diary->count--;
    printf("Entry deleted successfully!\n");
}

void saveDiary(DigitalDiary* diary) {
    FILE *file = fopen("diary.txt", "w");
    if (!file) {
        printf("Could not open file for saving diary.\n");
        return;
    }

    for (int i = 0; i < diary->count; i++) {
        fprintf(file, "%sTimestamp: %s", diary->entries[i].content, ctime(&diary->entries[i].timestamp));
    }
    fclose(file);
    printf("Diary saved successfully!\n");
}

void loadDiary(DigitalDiary* diary) {
    FILE *file = fopen("diary.txt", "r");
    if (!file) {
        printf("No saved diary found. Starting a new diary.\n");
        return;
    }

    while (diary->count < MAX_ENTRIES && fgets(diary->entries[diary->count].content, ENTRY_LENGTH, file)) {
        char timeBuffer[30];
        fgets(timeBuffer, sizeof(timeBuffer), file);
        diary->entries[diary->count].timestamp = time(NULL); // Set timestamp to current time
        diary->count++;
    }
    fclose(file);
    printf("Diary loaded successfully!\n");
}

void displayMenu() {
    printf("\n=== Digital Diary Menu ===\n");
    printf("1. Add Entry\n");
    printf("2. View Entries\n");
    printf("3. Delete Entry\n");
    printf("4. Save Diary\n");
    printf("5. Load Diary\n");
    printf("6. Exit\n");
    printf("==========================\n");
}

int main() {
    DigitalDiary diary;
    initializeDiary(&diary);
    loadDiary(&diary);

    int choice;
    while (1) {
        displayMenu();
        printf("Choose an option: ");
        scanf("%d", &choice);
        getchar();  // Consume newline character left in the buffer
        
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
                printf("Exiting... Goodbye!\n");
                return 0;
            default:
                printf("Invalid choice, please try again.\n");
        }
    }

    return 0;
}