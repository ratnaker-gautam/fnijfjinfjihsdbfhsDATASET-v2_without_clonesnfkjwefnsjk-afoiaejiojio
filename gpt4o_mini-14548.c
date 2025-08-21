//GPT-4o-mini DATASET v1.0 Category: Educational ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ENTRIES 100
#define NAME_LENGTH 50
#define TIME_LENGTH 20

typedef struct {
    char name[NAME_LENGTH];
    time_t timestamp;
} Entry;

void addEntry(Entry *entries, int *entryCount) {
    if (*entryCount >= MAX_ENTRIES) {
        printf("Entry limit reached!\n");
        return;
    }
    
    printf("Enter name: ");
    fgets(entries[*entryCount].name, NAME_LENGTH, stdin);
    entries[*entryCount].name[strcspn(entries[*entryCount].name, "\n")] = '\0'; // Remove newline
    
    entries[*entryCount].timestamp = time(NULL);
    (*entryCount)++;
    printf("Entry added successfully!\n");
}

void viewEntries(const Entry *entries, int entryCount) {
    if (entryCount == 0) {
        printf("No entries to display.\n");
        return;
    }
    
    printf("\n--- Log Entries ---\n");
    for (int i = 0; i < entryCount; i++) {
        char timeStr[TIME_LENGTH];
        struct tm *tm_info = localtime(&entries[i].timestamp);
        strftime(timeStr, TIME_LENGTH, "%Y-%m-%d %H:%M:%S", tm_info);
        
        printf("[%d] Name: %s, Timestamp: %s\n", i + 1, entries[i].name, timeStr);
    }
}

void deleteEntry(Entry *entries, int *entryCount) {
    if (*entryCount == 0) {
        printf("No entries to delete.\n");
        return;
    }
    
    int index;
    printf("Enter index of entry to delete (1 to %d): ", *entryCount);
    scanf("%d", &index);
    getchar(); // Consume newline
    
    if (index < 1 || index > *entryCount) {
        printf("Invalid index!\n");
        return;
    }
    
    for (int i = index - 1; i < *entryCount - 1; i++) {
        entries[i] = entries[i + 1];
    }
    
    (*entryCount)--;
    printf("Entry deleted successfully!\n");
}

void saveEntries(const Entry *entries, int entryCount) {
    FILE *file = fopen("entries.log", "w");
    if (file == NULL) {
        printf("Could not open file for writing.\n");
        return;
    }
    
    for (int i = 0; i < entryCount; i++) {
        char timeStr[TIME_LENGTH];
        struct tm *tm_info = localtime(&entries[i].timestamp);
        strftime(timeStr, TIME_LENGTH, "%Y-%m-%d %H:%M:%S", tm_info);
        fprintf(file, "%s,%s\n", entries[i].name, timeStr);
    }
    
    fclose(file);
    printf("Entries saved to 'entries.log' successfully!\n");
}

void loadEntries(Entry *entries, int *entryCount) {
    FILE *file = fopen("entries.log", "r");
    if (file == NULL) {
        printf("No previous entries found. Starting fresh.\n");
        return;
    }
    
    while (fscanf(file, "%49[^,],%19[^\n]\n", entries[*entryCount].name, (char *) &entries[*entryCount].timestamp) != EOF) {
        entries[*entryCount].timestamp = time(NULL); // Set a placeholder for timestamp
        (*entryCount)++;
    }
    fclose(file);
    printf("Loaded %d entries from 'entries.log'.\n", *entryCount);
}

int main() {
    Entry entries[MAX_ENTRIES];
    int entryCount = 0;
    int choice;
    
    loadEntries(entries, &entryCount);
    
    while (1) {
        printf("\n--- Entry Management System ---\n");
        printf("1. Add Entry\n");
        printf("2. View Entries\n");
        printf("3. Delete Entry\n");
        printf("4. Save Entries\n");
        printf("5. Load Entries from File\n");
        printf("6. Exit\n");
        printf("Choose an option (1-6): ");
        scanf("%d", &choice);
        getchar(); // Consume newline
        
        switch (choice) {
            case 1:
                addEntry(entries, &entryCount);
                break;
            case 2:
                viewEntries(entries, entryCount);
                break;
            case 3:
                deleteEntry(entries, &entryCount);
                break;
            case 4:
                saveEntries(entries, entryCount);
                break;
            case 5:
                loadEntries(entries, &entryCount);
                break;
            case 6:
                printf("Exiting the program...\n");
                exit(0);
            default:
                printf("Invalid option! Please select again.\n");
                break;
        }
    }
    
    return 0;
}