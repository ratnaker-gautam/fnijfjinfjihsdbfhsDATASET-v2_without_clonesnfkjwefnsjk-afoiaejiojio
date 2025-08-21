//GPT-4o-mini DATASET v1.0 Category: Digital Diary ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Structure to store diary entry
typedef struct {
    char date[11]; // Date in format YYYY-MM-DD
    char title[100];
    char content[500];
} DiaryEntry;

// Function to get the current date
void getCurrentDate(char *date) {
    time_t t = time(NULL);
    struct tm tm = *localtime(&t);
    sprintf(date, "%04d-%02d-%02d", tm.tm_year + 1900, tm.tm_mon + 1, tm.tm_mday);
}

// Function to add a diary entry
void addEntry(DiaryEntry *entries, int *count) {
    char currentDate[11];
    getCurrentDate(currentDate);
    
    printf("Title: ");
    getchar(); // Clear leftover newline from previous input
    fgets(entries[*count].title, sizeof(entries[*count].title), stdin);
    entries[*count].title[strcspn(entries[*count].title, "\n")] = 0; // Remove newline

    printf("Content: ");
    fgets(entries[*count].content, sizeof(entries[*count].content), stdin);
    entries[*count].content[strcspn(entries[*count].content, "\n")] = 0; // Remove newline

    strcpy(entries[*count].date, currentDate);
    (*count)++; // Increment the count of entries
    printf("Entry added successfully!\n");
}

// Function to display diary entries
void displayEntries(DiaryEntry *entries, int count) {
    if (count == 0) {
        printf("No entries found.\n");
        return;
    }
    for (int i = 0; i < count; i++) {
        printf("\nEntry %d:\n", i + 1);
        printf("Date: %s\n", entries[i].date);
        printf("Title: %s\n", entries[i].title);
        printf("Content: %s\n", entries[i].content);
    }
}

// Function to save entries to a file
void saveEntriesToFile(DiaryEntry *entries, int count) {
    FILE *fp = fopen("diary.txt", "w");
    if (!fp) {
        printf("Error opening file for writing.\n");
        return;
    }
    for (int i = 0; i < count; i++) {
        fprintf(fp, "%s\n%s\n%s\n", entries[i].date, entries[i].title, entries[i].content);
    }
    fclose(fp);
    printf("Entries saved to diary.txt\n");
}

// Function to load entries from a file
void loadEntriesFromFile(DiaryEntry *entries, int *count) {
    FILE *fp = fopen("diary.txt", "r");
    if (!fp) {
        printf("No saved entries found. Starting fresh.\n");
        return;
    }
    while (fscanf(fp, "%10s\n%99[^\n]\n%499[^\n]\n", entries[*count].date, entries[*count].title, entries[*count].content) != EOF) {
        (*count)++;
    }
    fclose(fp);
    printf("Entries loaded successfully! Total entries: %d\n", *count);
}

// Main function
int main() {
    DiaryEntry entries[100];
    int count = 0;
    int choice;

    loadEntriesFromFile(entries, &count);

    do {
        printf("\n--- Digital Diary ---\n");
        printf("1. Add Diary Entry\n");
        printf("2. Display Diary Entries\n");
        printf("3. Save Diary Entries\n");
        printf("4. Exit\n");
        printf("Choose an option: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addEntry(entries, &count);
                break;
            case 2:
                displayEntries(entries, count);
                break;
            case 3:
                saveEntriesToFile(entries, count);
                break;
            case 4:
                printf("Exiting the diary. Goodbye!\n");
                break;
            default:
                printf("Invalid option. Please try again.\n");
                break;
        }
    } while (choice != 4);

    return 0;
}