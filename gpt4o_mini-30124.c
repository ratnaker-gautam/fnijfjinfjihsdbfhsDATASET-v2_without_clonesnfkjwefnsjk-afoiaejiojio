//GPT-4o-mini DATASET v1.0 Category: Digital Diary ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ENTRIES 100
#define MAX_CONTENT 256
#define DATE_FORMAT "%Y-%m-%d"

struct DiaryEntry {
    char date[11];
    char content[MAX_CONTENT];
};

struct Diary {
    struct DiaryEntry entries[MAX_ENTRIES];
    int count;
};

void initDiary(struct Diary *diary) {
    diary->count = 0;
}

void addEntry(struct Diary *diary) {
    if (diary->count >= MAX_ENTRIES) {
        printf("Diary is full! Cannot add more entries.\n");
        return;
    }

    time_t t = time(NULL);
    struct tm *tm_info = localtime(&t);

    strftime(diary->entries[diary->count].date, sizeof(diary->entries[diary->count].date), DATE_FORMAT, tm_info);
    
    printf("Enter your diary entry: ");
    getchar(); // To capture newline character from previous input
    fgets(diary->entries[diary->count].content, MAX_CONTENT, stdin);
    
    // Remove newline character from end of content
    diary->entries[diary->count].content[strcspn(diary->entries[diary->count].content, "\n")] = 0;
    
    diary->count++;
    printf("Diary entry added on %s!\n", diary->entries[diary->count - 1].date);
}

void viewEntries(const struct Diary *diary) {
    if (diary->count == 0) {
        printf("Diary is empty.\n");
        return;
    }

    printf("Your Diary Entries:\n");
    for (int i = 0; i < diary->count; i++) {
        printf("[%s] %s\n", diary->entries[i].date, diary->entries[i].content);
    }
}

void searchEntries(const struct Diary *diary) {
    char date[11];
    int found = 0;

    printf("Enter date to search (YYYY-MM-DD): ");
    scanf("%10s", date);

    for (int i = 0; i < diary->count; i++) {
        if (strcmp(diary->entries[i].date, date) == 0) {
            printf("Entry found on [%s]: %s\n", diary->entries[i].date, diary->entries[i].content);
            found = 1;
        }
    }

    if (!found) {
        printf("No entries found on %s.\n", date);
    }
}

void displayMenu() {
    printf("\nDiary Menu:\n");
    printf("1. Add Entry\n");
    printf("2. View Entries\n");
    printf("3. Search Entry\n");
    printf("4. Exit\n");
    printf("Select an option: ");
}

int main() {
    struct Diary diary;
    initDiary(&diary);

    int choice;
    while (1) {
        displayMenu();
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            addEntry(&diary);
            break;
        case 2:
            viewEntries(&diary);
            break;
        case 3:
            searchEntries(&diary);
            break;
        case 4:
            printf("Exiting the diary. Have a great day!\n");
            exit(0);
        default:
            printf("Invalid choice! Please select again.\n");
        }
    }

    return 0;
}