//GPT-4o-mini DATASET v1.0 Category: Educational ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ENTRIES 100
#define ENTRY_LENGTH 256

void displayMenu() {
    printf("\n**** Gratitude Journal ****\n");
    printf("1. Add Gratitude Entry\n");
    printf("2. View Entries\n");
    printf("3. Delete Entry\n");
    printf("4. Exit\n");
    printf("***************************\n");
    printf("Choose an option: ");
}

void addEntry(char journal[][ENTRY_LENGTH], int *count) {
    if (*count >= MAX_ENTRIES) {
        printf("Journal is full! Cannot add more entries.\n");
        return;
    }

    printf("Enter your gratitude entry: ");
    getchar();  // Clear the newline left by previous input
    fgets(journal[*count], ENTRY_LENGTH, stdin);
    
    // Remove newline character added by fgets
    journal[*count][strcspn(journal[*count], "\n")] = 0;

    (*count)++;
    printf("Thank you for sharing your gratitude!\n");
}

void viewEntries(char journal[][ENTRY_LENGTH], int count) {
    if (count == 0) {
        printf("Your gratitude journal is empty.\n");
        return;
    }

    printf("\nYour Gratitude Entries:\n");
    for (int i = 0; i < count; i++) {
        printf("%d. %s\n", i + 1, journal[i]);
    }
}

void deleteEntry(char journal[][ENTRY_LENGTH], int *count) {
    if (*count == 0) {
        printf("Your gratitude journal is empty. No entry to delete.\n");
        return;
    }

    int entryNumber;
    printf("Enter the entry number to delete: ");
    scanf("%d", &entryNumber);

    if (entryNumber < 1 || entryNumber > *count) {
        printf("Invalid entry number!\n");
        return;
    }

    // Shift entries down
    for (int i = entryNumber - 1; i < *count - 1; i++) {
        strcpy(journal[i], journal[i + 1]);
    }

    (*count)--;
    printf("Entry %d deleted. Thank you for reflecting!\n", entryNumber);
}

void saveEntriesToFile(char journal[][ENTRY_LENGTH], int count) {
    FILE *file = fopen("gratitude_journal.txt", "w");
    if (file == NULL) {
        printf("Error: Could not open file for writing.\n");
        return;
    }

    for (int i = 0; i < count; i++) {
        fprintf(file, "%s\n", journal[i]);
    }

    fclose(file);
    printf("Your entries have been saved to gratitude_journal.txt\n");
}

void loadEntriesFromFile(char journal[][ENTRY_LENGTH], int *count) {
    FILE *file = fopen("gratitude_journal.txt", "r");
    if (file == NULL) {
        printf("No previous journal found. Starting fresh!\n");
        return;
    }

    while (*count < MAX_ENTRIES && fgets(journal[*count], ENTRY_LENGTH, file)) {
        journal[*count][strcspn(journal[*count], "\n")] = 0;  // Remove newline
        (*count)++;
    }

    fclose(file);
    printf("Your previous entries have been loaded!\n");
}

int main() {
    char journal[MAX_ENTRIES][ENTRY_LENGTH] = {0};  // Array of strings
    int entryCount = 0;
    int choice;

    loadEntriesFromFile(journal, &entryCount);

    do {
        displayMenu();
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addEntry(journal, &entryCount);
                break;
            case 2:
                viewEntries(journal, entryCount);
                break;
            case 3:
                deleteEntry(journal, &entryCount);
                break;
            case 4:
                printf("Thank you for using the Gratitude Journal! See you next time!\n");
                saveEntriesToFile(journal, entryCount);
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 4);

    return 0;
}