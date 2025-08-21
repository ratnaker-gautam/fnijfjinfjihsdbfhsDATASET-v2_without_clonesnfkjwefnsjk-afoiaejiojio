//GPT-4o-mini DATASET v1.0 Category: Digital Diary ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ENTRIES 100
#define MAX_CONTENT_LENGTH 256
#define MAX_DATE_LENGTH 11

typedef struct {
    char date[MAX_DATE_LENGTH];
    char content[MAX_CONTENT_LENGTH];
} DiaryEntry;

typedef struct {
    DiaryEntry entries[MAX_ENTRIES];
    int entry_count;
} Diary;

void initializeDiary(Diary *diary) {
    diary->entry_count = 0;
}

void addEntry(Diary *diary, const char *content) {
    if (diary->entry_count < MAX_ENTRIES) {
        time_t now = time(NULL);
        struct tm *tm_info = localtime(&now);
        
        strftime(diary->entries[diary->entry_count].date, MAX_DATE_LENGTH, "%Y-%m-%d", tm_info);
        strncpy(diary->entries[diary->entry_count].content, content, MAX_CONTENT_LENGTH);
        diary->entry_count++;
        printf("Diary entry added successfully!\n");
    } else {
        printf("Diary is full! Cannot add more entries.\n");
    }
}

void viewEntries(const Diary *diary) {
    if (diary->entry_count == 0) {
        printf("No entries found in the diary.\n");
        return;
    }
    for (int i = 0; i < diary->entry_count; i++) {
        printf("Date: %s\n", diary->entries[i].date);
        printf("Entry: %s\n", diary->entries[i].content);
        printf("-------------------------------\n");
    }
}

void deleteEntry(Diary *diary, int index) {
    if (index < 0 || index >= diary->entry_count) {
        printf("Invalid entry index!\n");
        return;
    }
    for (int i = index; i < diary->entry_count - 1; i++) {
        diary->entries[i] = diary->entries[i + 1];
    }
    diary->entry_count--;
    printf("Diary entry deleted successfully!\n");
}

void saveDiaryToFile(const Diary *diary, const char *filename) {
    FILE *file = fopen(filename, "w");
    if (file == NULL) {
        printf("Error opening file for writing!\n");
        return;
    }
    
    for (int i = 0; i < diary->entry_count; i++) {
        fprintf(file, "%s\n%s\n", diary->entries[i].date, diary->entries[i].content);
    }
    fclose(file);
    printf("Diary saved to file '%s' successfully!\n", filename);
}

void loadDiaryFromFile(Diary *diary, const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error opening file for reading!\n");
        return;
    }
    
    while (fscanf(file, "%[^\n]\n", diary->entries[diary->entry_count].date) != EOF &&
           fscanf(file, "%[^\n]\n", diary->entries[diary->entry_count].content) != EOF) {
        diary->entry_count++;
        if (diary->entry_count >= MAX_ENTRIES) {
            break;
        }
    }
    fclose(file);
    printf("Diary loaded from file '%s' successfully!\n", filename);
}

void displayMenu() {
    printf("=== Digital Diary ===\n");
    printf("1. Add Entry\n");
    printf("2. View Entries\n");
    printf("3. Delete Entry\n");
    printf("4. Save Diary to File\n");
    printf("5. Load Diary from File\n");
    printf("6. Exit\n");
    printf("======================\n");
}

int main() {
    Diary diary;
    initializeDiary(&diary);
    
    int choice;
    char content[MAX_CONTENT_LENGTH];
    char filename[50];

    while (1) {
        displayMenu();
        printf("Choose an option: ");
        scanf("%d", &choice);
        // Flush newline character from input buffer
        getchar();

        switch (choice) {
            case 1:
                printf("Write your diary entry: ");
                fgets(content, MAX_CONTENT_LENGTH, stdin);
                content[strcspn(content, "\n")] = 0; // Remove trailing newline
                addEntry(&diary, content);
                break;
            case 2:
                viewEntries(&diary);
                break;
            case 3:
                printf("Enter entry index to delete (0 to %d): ", diary.entry_count - 1);
                int index;
                scanf("%d", &index);
                deleteEntry(&diary, index);
                break;
            case 4:
                printf("Enter filename to save the diary: ");
                scanf("%s", filename);
                saveDiaryToFile(&diary, filename);
                break;
            case 5:
                printf("Enter filename to load the diary from: ");
                scanf("%s", filename);
                loadDiaryFromFile(&diary, filename);
                break;
            case 6:
                printf("Exiting the diary application. Goodbye!\n");
                exit(0);
            default:
                printf("Invalid option! Please try again.\n");
        }
    }

    return 0;
}