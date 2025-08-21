//GPT-4o-mini DATASET v1.0 Category: Digital Diary ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ENTRIES 100
#define ENTRY_LENGTH 512

typedef struct {
    char date[11]; // To hold date in format YYYY-MM-DD
    char entry[ENTRY_LENGTH];
} DiaryEntry;

typedef struct {
    DiaryEntry entries[MAX_ENTRIES];
    int count;
} DigitalDiary;

void initializeDiary(DigitalDiary *diary) {
    diary->count = 0;
}

void addEntry(DigitalDiary *diary) {
    if (diary->count >= MAX_ENTRIES) {
        printf("Diary is full. No more entries can be added.\n");
        return;
    }

    time_t t = time(NULL);
    struct tm tm = *localtime(&t);

    printf("Enter your diary entry (max %d characters):\n", ENTRY_LENGTH);
    getchar(); // To consume the newline from previous input
    fgets(diary->entries[diary->count].entry, ENTRY_LENGTH, stdin);
    
    snprintf(diary->entries[diary->count].date, sizeof(diary->entries[diary->count].date), "%04d-%02d-%02d", 
             tm.tm_year + 1900, tm.tm_mon + 1, tm.tm_mday); 

    diary->count++;
    printf("Your entry has been saved for date %s\n", diary->entries[diary->count - 1].date);
}

void viewEntries(DigitalDiary *diary) {
    if (diary->count == 0) {
        printf("No entries available in your diary.\n");
        return;
    }
    for (int i = 0; i < diary->count; i++) {
        printf("Date: %s\n", diary->entries[i].date);
        printf("Entry: %s", diary->entries[i].entry);
        printf("-------------\n");
    }
}

void searchEntry(DigitalDiary *diary) {
    char date[11];
    printf("Enter the date (YYYY-MM-DD) you want to search for:\n");
    scanf("%s", date);

    int found = 0;
    for (int i = 0; i < diary->count; i++) {
        if (strcmp(diary->entries[i].date, date) == 0) {
            printf("Entry found for date %s:\n", date);
            printf("%s", diary->entries[i].entry);
            found = 1;
            break;
        }
    }
    if (!found) {
        printf("No entry found for date %s.\n", date);
    }
}

void deleteEntry(DigitalDiary *diary) {
    char date[11];
    printf("Enter the date (YYYY-MM-DD) of the entry to delete:\n");
    scanf("%s", date);

    int found = 0;
    for (int i = 0; i < diary->count; i++) {
        if (strcmp(diary->entries[i].date, date) == 0) {
            found = 1;
            for (int j = i; j < diary->count - 1; j++) {
                diary->entries[j] = diary->entries[j + 1];
            }
            diary->count--;
            printf("Entry for date %s has been deleted successfully.\n", date);
            break;
        }
    }
    if (!found) {
        printf("No entry found for date %s.\n", date);
    }
}

void saveDiaryToFile(DigitalDiary *diary) {
    FILE *file = fopen("digital_diary.txt", "w");
    if (!file) {
        printf("Error opening file for writing.\n");
        return;
    }
    for (int i = 0; i < diary->count; i++) {
        fprintf(file, "Date: %s\n", diary->entries[i].date);
        fprintf(file, "Entry: %s", diary->entries[i].entry);
        fprintf(file, "-------------\n");
    }
    fclose(file);
    printf("Diary has been saved to digital_diary.txt\n");
}

void loadDiaryFromFile(DigitalDiary *diary) {
    FILE *file = fopen("digital_diary.txt", "r");
    if (!file) {
        printf("No diary file found. Starting with an empty diary.\n");
        return;
    }
    
    while (!feof(file) && diary->count < MAX_ENTRIES) {
        fscanf(file, "Date: %10s\n", diary->entries[diary->count].date);
        fgets(diary->entries[diary->count].entry, ENTRY_LENGTH, file);
        diary->count++;
    }
    fclose(file);
    printf("Diary has been loaded. You have %d entries.\n", diary->count);
}

int main() {
    DigitalDiary diary;
    initializeDiary(&diary);
    loadDiaryFromFile(&diary);

    int choice;
    do {
        printf("\n--- Digital Diary Menu ---\n");
        printf("1. Add Entry\n");
        printf("2. View Entries\n");
        printf("3. Search Entry\n");
        printf("4. Delete Entry\n");
        printf("5. Save Diary to file\n");
        printf("6. Exit\n");
        printf("Choose an option: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addEntry(&diary);
                break;
            case 2:
                viewEntries(&diary);
                break;
            case 3:
                searchEntry(&diary);
                break;
            case 4:
                deleteEntry(&diary);
                break;
            case 5:
                saveDiaryToFile(&diary);
                break;
            case 6:
                printf("Exiting the Digital Diary. Have a great day!\n");
                break;
            default:
                printf("Invalid choice! Please select again.\n");
        }
    } while (choice != 6);

    return 0;
}