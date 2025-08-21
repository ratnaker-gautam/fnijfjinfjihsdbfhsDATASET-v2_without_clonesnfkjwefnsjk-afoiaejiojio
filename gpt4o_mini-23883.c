//GPT-4o-mini DATASET v1.0 Category: Digital Diary ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ENTRIES 100
#define MAX_LENGTH 256

typedef struct {
    char date[20];
    char entry[MAX_LENGTH];
} DiaryEntry;

typedef struct {
    DiaryEntry entries[MAX_ENTRIES];
    int count;
} DigitalDiary;

void initDiary(DigitalDiary *diary) {
    diary->count = 0;
}

void addEntry(DigitalDiary *diary) {
    if (diary->count >= MAX_ENTRIES) {
        printf("Diary is full! Cannot add more entries.\n");
        return;
    }
    
    time_t t = time(NULL);
    struct tm tm = *localtime(&t);

    printf("Enter your diary entry: ");
    getchar(); // to consume the newline character left by previous input
    fgets(diary->entries[diary->count].entry, MAX_LENGTH, stdin);
    diary->entries[diary->count].entry[strcspn(diary->entries[diary->count].entry, "\n")] = 0; // Removing newline

    sprintf(diary->entries[diary->count].date, "%02d-%02d-%04d", tm.tm_mday, tm.tm_mon + 1, tm.tm_year + 1900);
    
    diary->count++;
    printf("Entry added on %s\n", diary->entries[diary->count - 1].date);
}

void displayEntries(const DigitalDiary *diary) {
    if (diary->count == 0) {
        printf("Your diary is empty!\n");
        return;
    }

    printf("\nYour Diary Entries:\n");
    for (int i = 0; i < diary->count; i++) {
        printf("[%d] - %s: %s\n", i + 1, diary->entries[i].date, diary->entries[i].entry);
    }
}

void searchEntry(const DigitalDiary *diary) {
    char search[MAX_LENGTH];
    printf("Enter a keyword to search: ");
    getchar(); // to consume the newline character left by previous input
    fgets(search, MAX_LENGTH, stdin);
    search[strcspn(search, "\n")] = 0; // Removing newline

    int found = 0;
    for (int i = 0; i < diary->count; i++) {
        if (strstr(diary->entries[i].entry, search) != NULL) {
            printf("Found in entry [%d]: %s - %s\n", i + 1, diary->entries[i].date, diary->entries[i].entry);
            found = 1;
        }
    }

    if (!found) {
        printf("No entries found containing the keyword: %s\n", search);
    }
}

void deleteEntry(DigitalDiary *diary) {
    int index;
    displayEntries(diary);
    if (diary->count == 0) return;

    printf("Enter the entry number to delete: ");
    scanf("%d", &index);
    if (index < 1 || index > diary->count) {
        printf("Invalid entry number!\n");
        return;
    }

    for (int i = index - 1; i < diary->count - 1; i++) {
        diary->entries[i] = diary->entries[i + 1];
    }
    diary->count--;
    printf("Entry %d deleted successfully.\n", index);
}

void diaryMenu() {
    DigitalDiary diary;
    initDiary(&diary);
    int choice;

    do {
        printf("\nWelcome to the Digital Diary of Sherlock Holmes\n");
        printf("---------------------------------------------\n");
        printf("1. Add Entry\n");
        printf("2. Display Entries\n");
        printf("3. Search Entry\n");
        printf("4. Delete Entry\n");
        printf("5. Exit\n");
        printf("Select an option: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addEntry(&diary);
                break;
            case 2:
                displayEntries(&diary);
                break;
            case 3:
                searchEntry(&diary);
                break;
            case 4:
                deleteEntry(&diary);
                break;
            case 5:
                printf("Exiting the diary. Until next time, Watson!\n");
                break;
            default:
                printf("Invalid choice! Please choose again.\n");
                break;
        }
    } while (choice != 5);
}

int main() {
    diaryMenu();
    return 0;
}