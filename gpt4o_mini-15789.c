//GPT-4o-mini DATASET v1.0 Category: Digital Diary ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ENTRIES 100
#define MAX_TEXT_LENGTH 500

typedef struct {
    char date[11]; // format: YYYY-MM-DD
    char entry[MAX_TEXT_LENGTH];
} DiaryEntry;

typedef struct {
    DiaryEntry entries[MAX_ENTRIES];
    int count;
} Diary;

// Function prototypes
void initializeDiary(Diary* diary);
void addEntry(Diary* diary);
void viewEntries(const Diary* diary);
void saveDiary(const Diary* diary);
void loadDiary(Diary* diary);
void clearScreen();

int main() {
    Diary myDiary;
    int choice;

    initializeDiary(&myDiary);
    loadDiary(&myDiary);

    do {
        clearScreen();
        printf("=== Digital Diary ===\n");
        printf("1. Add Entry\n");
        printf("2. View Entries\n");
        printf("3. Save Diary\n");
        printf("4. Exit\n");
        printf("Choose an option: ");
        scanf("%d", &choice);
        getchar(); // Catch the newline character

        switch (choice) {
            case 1:
                addEntry(&myDiary);
                break;
            case 2:
                viewEntries(&myDiary);
                break;
            case 3:
                saveDiary(&myDiary);
                break;
            case 4:
                printf("Exiting the diary. Have a great day!\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
                break;
        }
        if (choice != 4) {
            printf("Press Enter to continue...");
            getchar(); // Wait for user to press Enter
        }
    } while (choice != 4);

    return 0;
}

void initializeDiary(Diary* diary) {
    diary->count = 0;
}

void addEntry(Diary* diary) {
    if (diary->count >= MAX_ENTRIES) {
        printf("Diary is full! Cannot add more entries.\n");
        return;
    }

    time_t t = time(NULL);
    struct tm tm = *localtime(&t);
    sprintf(diary->entries[diary->count].date, "%04d-%02d-%02d", tm.tm_year + 1900, tm.tm_mon + 1, tm.tm_mday);
    printf("Enter your diary entry: ");
    fgets(diary->entries[diary->count].entry, MAX_TEXT_LENGTH, stdin);
    diary->count++;
    printf("Entry added successfully!\n");
}

void viewEntries(const Diary* diary) {
    if (diary->count == 0) {
        printf("No entries found in the diary.\n");
        return;
    }

    printf("=== Diary Entries ===\n");
    for (int i = 0; i < diary->count; i++) {
        printf("%s: %s", diary->entries[i].date, diary->entries[i].entry);
    }
}

void saveDiary(const Diary* diary) {
    FILE* file = fopen("diary.txt", "w");
    if (!file) {
        printf("Error opening file for saving.\n");
        return;
    }

    for (int i = 0; i < diary->count; i++) {
        fprintf(file, "%s: %s", diary->entries[i].date, diary->entries[i].entry);
    }

    fclose(file);
    printf("Diary saved successfully!\n");
}

void loadDiary(Diary* diary) {
    FILE* file = fopen("diary.txt", "r");
    if (!file) {
        printf("No saved diary found. Starting with a fresh diary.\n");
        return;
    }

    while (fgets(diary->entries[diary->count].date, sizeof(diary->entries[diary->count].date), file) && 
           fgets(diary->entries[diary->count].entry, sizeof(diary->entries[diary->count].entry), file)) {
        diary->count++;
    }

    fclose(file);
    printf("Diary loaded successfully with %d entries.\n", diary->count);
}

void clearScreen() {
    // ANSI escape code for clearing the screen
    printf("\033[H\033[J");
}