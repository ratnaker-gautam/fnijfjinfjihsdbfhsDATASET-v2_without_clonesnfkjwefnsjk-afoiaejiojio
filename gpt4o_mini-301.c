//GPT-4o-mini DATASET v1.0 Category: Digital Diary ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ENTRIES 100
#define MAX_TEXT_SIZE 256
#define DATE_FORMAT_SIZE 20

typedef struct {
    char entryText[MAX_TEXT_SIZE];
    char date[DATE_FORMAT_SIZE];
} DiaryEntry;

typedef struct {
    DiaryEntry entries[MAX_ENTRIES];
    int count;
} DigitalDiary;

void initializeDiary(DigitalDiary *diary) {
    diary->count = 0;
    printf("Digital Diary Initialized! Ready to log entries.\n");
}

void getCurrentDate(char *buffer, size_t size) {
    time_t now = time(NULL);
    struct tm *tm_info = localtime(&now);
    strftime(buffer, size, "%Y-%m-%d %H:%M:%S", tm_info);
}

void addEntry(DigitalDiary *diary) {
    if (diary->count >= MAX_ENTRIES) {
        printf("Diary is full! Cannot add more entries.\n");
        return;
    }

    printf("Enter your diary entry: ");
    fgets(diary->entries[diary->count].entryText, MAX_TEXT_SIZE, stdin);
    
    // Remove newline character if present
    diary->entries[diary->count].entryText[strcspn(diary->entries[diary->count].entryText, "\n")] = '\0';

    getCurrentDate(diary->entries[diary->count].date, DATE_FORMAT_SIZE);
    
    diary->count++;
    printf("Entry added successfully on %s.\n", diary->entries[diary->count - 1].date);
}

void displayEntries(const DigitalDiary *diary) {
    if (diary->count == 0) {
        printf("No entries found in the diary.\n");
        return;
    }

    printf("--- Your Diary Entries ---\n");
    for (int i = 0; i < diary->count; i++) {
        printf("Entry %d (%s): %s\n", i + 1, diary->entries[i].date, diary->entries[i].entryText);
    }
    printf("-------------------------\n");
}

void saveDiaryToFile(const DigitalDiary *diary, const char *filename) {
    FILE *file = fopen(filename, "w");
    if (file == NULL) {
        printf("Error opening file for saving. Ensure you have write permissions.\n");
        return;
    }

    fwrite(diary, sizeof(DigitalDiary), 1, file);
    fclose(file);
    printf("Diary saved to %s successfully.\n", filename);
}

void loadDiaryFromFile(DigitalDiary *diary, const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        printf("No previous diary found. Starting fresh!\n");
        return;
    }
    
    fread(diary, sizeof(DigitalDiary), 1, file);
    fclose(file);
    printf("Diary loaded from %s successfully with %d entries.\n", filename, diary->count);
}

int main() {
    DigitalDiary myDiary;
    const char *filename = "my_diary.dat";
    int choice;

    initializeDiary(&myDiary);
    loadDiaryFromFile(&myDiary, filename);

    do {
        printf("\n--- Digital Diary Menu ---\n");
        printf("1. Add Entry\n");
        printf("2. Display Entries\n");
        printf("3. Save Diary\n");
        printf("4. Load Diary\n");
        printf("0. Exit\n");
        printf("Choose an option: ");
        scanf("%d", &choice);
        getchar(); // Consume newline character left from scanf

        switch (choice) {
            case 1:
                addEntry(&myDiary);
                break;
            case 2:
                displayEntries(&myDiary);
                break;
            case 3:
                saveDiaryToFile(&myDiary, filename);
                break;
            case 4:
                loadDiaryFromFile(&myDiary, filename);
                break;
            case 0:
                printf("Exiting the Digital Diary. Have a great day!\n");
                break;
            default:
                printf("Invalid option! Please try again.\n");
        }
    } while (choice != 0);

    return 0;
}