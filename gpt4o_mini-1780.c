//GPT-4o-mini DATASET v1.0 Category: Digital Diary ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ENTRIES 100
#define MAX_TITLE 100
#define MAX_CONTENT 1000

typedef struct {
    char title[MAX_TITLE];
    char content[MAX_CONTENT];
} DiaryEntry;

DiaryEntry diary[MAX_ENTRIES];
int entryCount = 0;

void addEntry() {
    if (entryCount >= MAX_ENTRIES) {
        printf("Diary is full! Cannot add more entries.\n");
        return;
    }
    printf("Enter title: ");
    getchar(); // consume newline
    fgets(diary[entryCount].title, MAX_TITLE, stdin);
    diary[entryCount].title[strcspn(diary[entryCount].title, "\n")] = 0; // remove newline

    printf("Enter content: ");
    fgets(diary[entryCount].content, MAX_CONTENT, stdin);
    diary[entryCount].content[strcspn(diary[entryCount].content, "\n")] = 0; // remove newline

    entryCount++;
    printf("Entry added successfully!\n");
}

void viewEntries() {
    if (entryCount == 0) {
        printf("No entries found!\n");
        return;
    }
    for (int i = 0; i < entryCount; i++) {
        printf("Entry %d: %s\n", i + 1, diary[i].title);
        printf("%s\n", diary[i].content);
        printf("-------------------------\n");
    }
}

void editEntry() {
    int index;
    printf("Enter the index of the entry you want to edit (1-%d): ", entryCount);
    scanf("%d", &index);
    if (index < 1 || index > entryCount) {
        printf("Invalid index!\n");
        return;
    }
    index--; // adjust for 0-based index
    printf("Editing Entry: %s\n", diary[index].title);
    printf("Enter new content: ");
    getchar(); // consume newline
    fgets(diary[index].content, MAX_CONTENT, stdin);
    diary[index].content[strcspn(diary[index].content, "\n")] = 0; // remove newline
    printf("Entry updated successfully!\n");
}

void deleteEntry() {
    int index;
    printf("Enter the index of the entry you want to delete (1-%d): ", entryCount);
    scanf("%d", &index);
    if (index < 1 || index > entryCount) {
        printf("Invalid index!\n");
        return;
    }
    index--; // adjust for 0-based index
    for (int i = index; i < entryCount - 1; i++) {
        diary[i] = diary[i + 1]; // shift entries
    }
    entryCount--;
    printf("Entry deleted successfully!\n");
}

void displayMenu() {
    printf("Digital Diary\n");
    printf("1. Add Entry\n");
    printf("2. View Entries\n");
    printf("3. Edit Entry\n");
    printf("4. Delete Entry\n");
    printf("5. Exit\n");
}

int main() {
    int choice;
    do {
        displayMenu();
        printf("Choose an option: ");
        scanf("%d", &choice);
        switch (choice) {
            case 1:
                addEntry();
                break;
            case 2:
                viewEntries();
                break;
            case 3:
                editEntry();
                break;
            case 4:
                deleteEntry();
                break;
            case 5:
                printf("Exiting the diary. Goodbye!\n");
                break;
            default:
                printf("Invalid option! Please try again.\n");
        }
    } while (choice != 5);
    return 0;
}