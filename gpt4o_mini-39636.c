//GPT-4o-mini DATASET v1.0 Category: Digital Diary ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ENTRIES 100
#define ENTRY_LENGTH 256

typedef struct {
    char date[11]; // Format: YYYY-MM-DD
    char entry[ENTRY_LENGTH];
} DiaryEntry;

void addEntry(DiaryEntry entries[], int *count) {
    if (*count >= MAX_ENTRIES) {
        printf("Diary is full! Can't add more entries.\n");
        return;
    }

    time_t t = time(NULL);
    struct tm tm = *localtime(&t);
    
    // Set current date
    sprintf(entries[*count].date, "%04d-%02d-%02d", tm.tm_year + 1900, tm.tm_mon + 1, tm.tm_mday);
    
    printf("Enter your diary entry for %s: ", entries[*count].date);
    getchar(); // Clear the newline left by the previous input
    fgets(entries[*count].entry, ENTRY_LENGTH, stdin);
    entries[*count].entry[strcspn(entries[*count].entry, "\n")] = 0; // Remove newline

    (*count)++;
    printf("Entry added successfully!\n");
}

void viewEntries(DiaryEntry entries[], int count) {
    if (count == 0) {
        printf("Diary is empty! No entries to view.\n");
        return;
    }

    for (int i = 0; i < count; i++) {
        printf("\nDate: %s\nEntry: %s\n", entries[i].date, entries[i].entry);
    }
}

void saveEntries(DiaryEntry entries[], int count) {
    FILE *file = fopen("diary_entries.txt", "w");
    if (file == NULL) {
        printf("Error opening file to save entries.\n");
        return;
    }

    for (int i = 0; i < count; i++) {
        fprintf(file, "%s\n%s\n", entries[i].date, entries[i].entry);
    }

    fclose(file);
    printf("Entries saved successfully to diary_entries.txt.\n");
}

void loadEntries(DiaryEntry entries[], int *count) {
    FILE *file = fopen("diary_entries.txt", "r");
    if (file == NULL) {
        printf("No previous entries found. Starting a new diary.\n");
        return;
    }

    while (fscanf(file, "%10s\n%255[^\n]\n", entries[*count].date, entries[*count].entry) == 2) {
        (*count)++;
        if (*count >= MAX_ENTRIES) {
            break;
        }
    }

    fclose(file);
    printf("Entries loaded successfully!\n");
}

void displayMenu() {
    printf("\n--- Digital Diary Menu ---\n");
    printf("1. Add Entry\n");
    printf("2. View Entries\n");
    printf("3. Save Entries\n");
    printf("4. Load Entries\n");
    printf("5. Exit\n");
    printf("--------------------------\n");
}

int main() {
    DiaryEntry entries[MAX_ENTRIES];
    int count = 0;
    int choice;

    loadEntries(entries, &count);

    while (1) {
        displayMenu();
        printf("Choose an option: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addEntry(entries, &count);
                break;
            case 2:
                viewEntries(entries, count);
                break;
            case 3:
                saveEntries(entries, count);
                break;
            case 4:
                loadEntries(entries, &count);
                break;
            case 5:
                printf("Exiting the diary. Goodbye!\n");
                exit(0);
            default:
                printf("Invalid option! Please try again.\n");
                break;
        }
    }

    return 0;
}