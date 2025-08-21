//GPT-4o-mini DATASET v1.0 Category: Digital Diary ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ENTRIES 100
#define ENTRY_SIZE 512
#define DATE_SIZE 20

typedef struct {
    char date[DATE_SIZE];
    char entry[ENTRY_SIZE];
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
        printf("Diary is full! Cannot add more entries.\n");
        return;
    }
  
    time_t t = time(NULL);
    struct tm *tm_info = localtime(&t);
  
    strftime(diary->entries[diary->count].date, DATE_SIZE, "%Y-%m-%d %H:%M:%S", tm_info);
  
    printf("Enter your diary entry (max 512 characters):\n");
    fgets(diary->entries[diary->count].entry, ENTRY_SIZE, stdin);
  
    // Remove newline character from entry if present
    diary->entries[diary->count].entry[strcspn(diary->entries[diary->count].entry, "\n")] = 0;
  
    diary->count++;
    printf("Diary entry added successfully!\n");
}

void viewEntries(const DigitalDiary *diary) {
    if (diary->count == 0) {
        printf("No entries in the diary.\n");
        return;
    }
  
    printf("Your Diary Entries:\n");
    for (int i = 0; i < diary->count; i++) {
        printf("Date: %s\n", diary->entries[i].date);
        printf("Entry: %s\n\n", diary->entries[i].entry);
    }
}

void searchEntry(const DigitalDiary *diary) {
    char searchTerm[100];
    printf("Enter a keyword to search for in your diary:\n");
    fgets(searchTerm, 100, stdin);
    searchTerm[strcspn(searchTerm, "\n")] = 0; // Remove newline character
  
    printf("Search Results:\n");
    int found = 0;
    for (int i = 0; i < diary->count; i++) {
        if (strstr(diary->entries[i].entry, searchTerm) != NULL) {
            printf("Date: %s\n", diary->entries[i].date);
            printf("Entry: %s\n\n", diary->entries[i].entry);
            found = 1;
        }
    }
    if (!found) {
        printf("No entries found containing: %s\n", searchTerm);
    }
}

void saveDiary(const DigitalDiary *diary) {
    FILE *file = fopen("diary.txt", "w");
    if (file == NULL) {
        printf("Error opening file for writing!\n");
        return;
    }
    for (int i = 0; i < diary->count; i++) {
        fprintf(file, "%s\n%s\n", diary->entries[i].date, diary->entries[i].entry);
    }
    fclose(file);
    printf("Diary saved to diary.txt successfully!\n");
}

void loadDiary(DigitalDiary *diary) {
    FILE *file = fopen("diary.txt", "r");
    if (file == NULL) {
        printf("No previous diary file found. Starting a new one.\n");
        return;
    }
  
    while (fscanf(file, "%19[^\n]\n%511[^\n]\n", diary->entries[diary->count].date, diary->entries[diary->count].entry) == 2 &&
           diary->count < MAX_ENTRIES) {
        diary->count++;
    }
    fclose(file);
    printf("Diary loaded successfully! You have %d entries.\n", diary->count);
}

int main() {
    DigitalDiary diary;
    initializeDiary(&diary);
    loadDiary(&diary);
  
    int choice;
    do {
        printf("\nDigital Diary Menu:\n");
        printf("1. Add Entry\n");
        printf("2. View Entries\n");
        printf("3. Search Entry\n");
        printf("4. Save Diary\n");
        printf("5. Exit\n");
        printf("Choose an option (1-5): ");
      
        scanf("%d", &choice);
        getchar(); // Clear the newline character from input buffer
      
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
                saveDiary(&diary);
                break;
            case 5:
                printf("Exiting the diary application. Goodbye!\n");
                break;
            default:
                printf("Invalid choice, please try again.\n");
        }
    } while (choice != 5);

    return 0;
}