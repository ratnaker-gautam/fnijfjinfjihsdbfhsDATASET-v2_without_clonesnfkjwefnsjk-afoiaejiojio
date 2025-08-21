//GPT-4o-mini DATASET v1.0 Category: Digital Diary ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ENTRIES 100
#define MAX_LENGTH 256

typedef struct Entry {
    char date[11];
    char content[MAX_LENGTH];
} Entry;

typedef struct Diary {
    Entry entries[MAX_ENTRIES];
    int count;
} Diary;

void initDiary(Diary* diary) {
    diary->count = 0;
}

void addEntry(Diary* diary) {
    if (diary->count >= MAX_ENTRIES) {
        printf("Diary is full, cannot add more entries.\n");
        return;
    }

    time_t t = time(NULL);
    struct tm tm = *localtime(&t);
    
    // Format the date
    sprintf(diary->entries[diary->count].date, "%04d-%02d-%02d", tm.tm_year + 1900, tm.tm_mon + 1, tm.tm_mday);
    
    printf("Enter your diary entry: ");
    getchar(); // consume newline
    fgets(diary->entries[diary->count].content, MAX_LENGTH, stdin);
    
    // Remove newline character from entry
    diary->entries[diary->count].content[strcspn(diary->entries[diary->count].content, "\n")] = '\0';
    
    diary->count++;
    printf("Entry added on %s.\n", diary->entries[diary->count - 1].date);
}

void viewEntries(Diary* diary) {
    printf("\n===== Your Diary Entries =====\n");
    for (int i = 0; i < diary->count; i++) {
        printf("[%d] %s: %s\n", i + 1, diary->entries[i].date, diary->entries[i].content);
    }
    printf("==============================\n\n");
}

void saveDiary(Diary* diary) {
    FILE* file = fopen("diary.txt", "w");
    if (!file) {
        printf("Could not open diary.txt for writing.\n");
        return;
    }

    for (int i = 0; i < diary->count; i++) {
        fprintf(file, "[%s] %s\n", diary->entries[i].date, diary->entries[i].content);
    }

    fclose(file);
    printf("Diary saved to diary.txt.\n");
}

void loadDiary(Diary* diary) {
    FILE* file = fopen("diary.txt", "r");
    if (!file) {
        printf("Diary file not found. Start a new diary.\n");
        return;
    }

    diary->count = 0;
    while (fgets(diary->entries[diary->count].content, MAX_LENGTH, file)) {
        // Extract date from entry
        sscanf(diary->entries[diary->count].content, "[%[^]]]", diary->entries[diary->count].date);
        // Remove newline character
        diary->entries[diary->count].content[strcspn(diary->entries[diary->count].content, "\n")] = 0;
        diary->count++;
    }

    fclose(file);
    printf("Diary loaded with %d entries.\n", diary->count);
}

void displayMenu() {
    printf("\n===== Digital Diary Menu =====\n");
    printf("1. Add a new entry\n");
    printf("2. View all entries\n");
    printf("3. Save diary\n");
    printf("4. Load diary\n");
    printf("5. Exit\n");
    printf("==============================\n");
    printf("Choose an option: ");
}

int main() {
    Diary myDiary;
    initDiary(&myDiary);

    int choice;
    loadDiary(&myDiary);   // Load existing diary entries if they exist

    while (1) {
        displayMenu();
        scanf("%d", &choice);
        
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
                loadDiary(&myDiary);
                break;
            case 5:
                printf("Thank you for using the Digital Diary. Goodbye!\n");
                exit(0);
            default:
                printf("Invalid option. Please try again.\n");
        }
    }

    return 0;
}