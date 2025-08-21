//MISTRAL-7B DATASET v1.0 Category: Digital Diary ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define DIARY_SIZE 50

typedef struct DiaryEntry {
    char title[50];
    char content[150];
    time_t timestamp;
} DiaryEntry;

DiaryEntry diary[DIARY_SIZE];
int diaryIndex = 0;

void printMenu() {
    printf("\n--- Digital Diary ---\n");
    printf("1. Add Entry\n");
    printf("2. View Entries\n");
    printf("3. Edit Entry\n");
    printf("4. Delete Entry\n");
    printf("5. Exit\n");
}

int main() {
    int choice;
    while (1) {
        printMenu();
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
                printf("Goodbye!\n");
                exit(0);
            default:
                printf("Invalid option. Please try again.\n");
        }
    }
}

void addEntry() {
    if (diaryIndex >= DIARY_SIZE) {
        printf("Diary is full. Cannot add entry.\n");
        return;
    }
    DiaryEntry *entry = &diary[diaryIndex];
    printf("Enter title: ");
    scanf("%s", entry->title);
    printf("Enter content: ");
    scanf("%[^\n]s", entry->content);
    entry->timestamp = time(NULL);
    diaryIndex++;
    printf("Entry added successfully.\n");
}

void viewEntries() {
    if (diaryIndex == 0) {
        printf("No entries in the diary.\n");
        return;
    }
    printf("--- Diary Entries ---\n");
    for (int i = 0; i < diaryIndex; i++) {
        DiaryEntry *entry = &diary[i];
        printf("\nTitle: %s", entry->title);
        printf("\nContent: %s", entry->content);
        printf("\nTimestamp: %s", ctime(&entry->timestamp));
    }
}

void editEntry() {
    int index;
    printf("Enter index of entry to edit: ");
    scanf("%d", &index);
    if (index >= diaryIndex || index < 0) {
        printf("Invalid index. Cannot edit entry.\n");
        return;
    }
    DiaryEntry *entry = &diary[index];
    printf("Enter new title: ");
    scanf("%s", entry->title);
    printf("Enter new content: ");
    scanf("%[^\n]s", entry->content);
    printf("Entry edited successfully.\n");
}

void deleteEntry() {
    int index;
    printf("Enter index of entry to delete: ");
    scanf("%d", &index);
    if (index >= diaryIndex || index < 0) {
        printf("Invalid index. Cannot delete entry.\n");
        return;
    }
    for (int i = index; i < diaryIndex - 1; i++) {
        DiaryEntry *entry = &diary[i];
        memcpy(entry, &diary[i + 1], sizeof(DiaryEntry));
    }
    diaryIndex--;
    printf("Entry deleted successfully.\n");
}