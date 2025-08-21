//GPT-4o-mini DATASET v1.0 Category: Digital Diary ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ENTRIES 100
#define MAX_ENTRY_LENGTH 1024
#define DIARY_FILE "diary.txt"

typedef struct {
    char entries[MAX_ENTRIES][MAX_ENTRY_LENGTH];
    int count;
} Diary;

void initializeDiary(Diary *diary) {
    diary->count = 0;
    FILE *file = fopen(DIARY_FILE, "a+");
    if (file) {
        fclose(file);
    } else {
        perror("Error initializing diary file");
    }
}

void addEntry(Diary *diary) {
    if (diary->count >= MAX_ENTRIES) {
        printf("Diary is full! Please delete an entry before adding a new one.\n");
        return;
    }
    char entry[MAX_ENTRY_LENGTH];
    printf("Enter your diary entry (max %d characters):\n", MAX_ENTRY_LENGTH - 1);
    fgets(entry, sizeof(entry), stdin);
    entry[strcspn(entry, "\n")] = 0; // Remove newline characters

    strcpy(diary->entries[diary->count], entry);
    diary->count++;

    FILE *file = fopen(DIARY_FILE, "a");
    if (file) {
        fprintf(file, "%s\n", entry);
        fclose(file);
    } else {
        perror("Error writing to diary file");
    }

    printf("Diary entry added successfully!\n");
}

void readEntries(Diary *diary) {
    char line[MAX_ENTRY_LENGTH];
    FILE *file = fopen(DIARY_FILE, "r");
    if (file) {
        printf("\n--- Your Diary Entries ---\n");
        while (fgets(line, sizeof(line), file)) {
            printf("%s", line);
        }
        fclose(file);
    } else {
        perror("Error reading diary file");
    }
}

void deleteEntry(Diary *diary) {
    if (diary->count <= 0) {
        printf("No entries to delete. Your diary is empty!\n");
        return;
    }

    readEntries(diary);
    int entryNumber;
    printf("Enter the entry number you wish to delete (1-%d): ", diary->count);
    scanf("%d", &entryNumber);
    getchar(); // To consume the newline character

    if (entryNumber < 1 || entryNumber > diary->count) {
        printf("Invalid entry number!\n");
        return;
    }

    for (int i = entryNumber - 1; i < diary->count - 1; i++) {
        strcpy(diary->entries[i], diary->entries[i + 1]);
    }
    diary->count--;

    FILE *file = fopen(DIARY_FILE, "w");
    if (file) {
        for (int i = 0; i < diary->count; i++) {
            fprintf(file, "%s\n", diary->entries[i]);
        }
        fclose(file);
        printf("Entry deleted successfully!\n");
    } else {
        perror("Error rewriting diary file");
    }
}

int main() {
    Diary myDiary;
    initializeDiary(&myDiary);
    int choice;

    do {
        printf("\n--- Digital Diary Menu ---\n");
        printf("1. Add Entry\n");
        printf("2. Read Entries\n");
        printf("3. Delete Entry\n");
        printf("4. Exit\n");
        printf("Choose an option: ");
        scanf("%d", &choice);
        getchar(); // To consume the newline character

        switch (choice) {
            case 1:
                addEntry(&myDiary);
                break;
            case 2:
                readEntries(&myDiary);
                break;
            case 3:
                deleteEntry(&myDiary);
                break;
            case 4:
                printf("Exiting the Digital Diary. Happy writing!\n");
                break;
            default:
                printf("Invalid choice. Please select again.\n");
                break;
        }
    } while (choice != 4);

    return 0;
}