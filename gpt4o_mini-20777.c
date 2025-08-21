//GPT-4o-mini DATASET v1.0 Category: Digital Diary ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ENTRIES 100
#define MAX_LENGTH 256
#define MAX_TITLE 64

typedef struct {
    char title[MAX_TITLE];
    char content[MAX_LENGTH];
    time_t timestamp;
} DiaryEntry;

typedef struct {
    DiaryEntry entries[MAX_ENTRIES];
    int count;
} DigitalDiary;

void initializeDiary(DigitalDiary* diary) {
    diary->count = 0;
}

void addEntry(DigitalDiary* diary, const char* title, const char* content) {
    if (diary->count >= MAX_ENTRIES) {
        printf("Diary is full. Cannot add new entry.\n");
        return;
    }
    strncpy(diary->entries[diary->count].title, title, MAX_TITLE - 1);
    strncpy(diary->entries[diary->count].content, content, MAX_LENGTH - 1);
    diary->entries[diary->count].timestamp = time(NULL);
    diary->count++;
    printf("New entry added successfully!\n");
}

void displayEntries(const DigitalDiary* diary) {
    if (diary->count == 0) {
        printf("No entries found in the diary.\n");
        return;
    }
    for (int i = 0; i < diary->count; i++) {
        char buffer[26];
        struct tm* tm_info;
        tm_info = localtime(&diary->entries[i].timestamp);
        strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", tm_info);
        
        printf("\nEntry %d:\n", i + 1);
        printf("Title: %s\n", diary->entries[i].title);
        printf("Content: %s\n", diary->entries[i].content);
        printf("Date: %s\n", buffer);
    }
}

void saveDiary(const DigitalDiary* diary, const char* filename) {
    FILE* file = fopen(filename, "wb");
    if (!file) {
        printf("Error opening file for writing.\n");
        return;
    }
    fwrite(diary, sizeof(DigitalDiary), 1, file);
    fclose(file);
    printf("Diary saved successfully to %s\n", filename);
}

void loadDiary(DigitalDiary* diary, const char* filename) {
    FILE* file = fopen(filename, "rb");
    if (!file) {
        printf("Error opening file for reading. Creating a new diary.\n");
        initializeDiary(diary);
        return;
    }
    fread(diary, sizeof(DigitalDiary), 1, file);
    fclose(file);
    printf("Diary loaded successfully from %s\n", filename);
}

int main() {
    DigitalDiary diary;
    loadDiary(&diary, "diary.dat");

    int choice;
    char title[MAX_TITLE];
    char content[MAX_LENGTH];

    while (1) {
        printf("\n=== Digital Diary Menu ===\n");
        printf("1. Add New Entry\n");
        printf("2. Display Entries\n");
        printf("3. Save Diary\n");
        printf("4. Exit\n");
        printf("Choose an option: ");
        
        if (scanf("%d", &choice) != 1) {
            printf("Invalid input! Please enter a number.\n");
            while (getchar() != '\n'); // clear the input buffer
            continue;
        }

        switch (choice) {
            case 1:
                printf("Enter title: ");
                getchar(); // to consume the newline
                fgets(title, MAX_TITLE, stdin);
                title[strcspn(title, "\n")] = '\0'; // remove the newline character

                printf("Enter content: ");
                fgets(content, MAX_LENGTH, stdin);
                content[strcspn(content, "\n")] = '\0'; // remove the newline character

                addEntry(&diary, title, content);
                break;
            case 2:
                displayEntries(&diary);
                break;
            case 3:
                saveDiary(&diary, "diary.dat");
                break;
            case 4:
                saveDiary(&diary, "diary.dat");
                printf("Exiting the diary. Goodbye!\n");
                return 0;
            default:
                printf("Invalid option! Please try again.\n");
                break;
        }
    }

    return 0;
}