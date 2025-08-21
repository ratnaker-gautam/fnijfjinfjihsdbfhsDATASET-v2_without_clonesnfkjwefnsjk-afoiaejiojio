//GPT-4o-mini DATASET v1.0 Category: Digital Diary ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ENTRIES 100
#define MAX_LENGTH 256
#define FILENAME "diary_entries.txt"

struct DiaryEntry {
    char date[MAX_LENGTH];
    char content[MAX_LENGTH];
};

struct DigitalDiary {
    struct DiaryEntry entries[MAX_ENTRIES];
    int entry_count;
};

void initializeDiary(struct DigitalDiary *diary) {
    diary->entry_count = 0;
}

void addEntry(struct DigitalDiary *diary, const char *content) {
    if (diary->entry_count < MAX_ENTRIES) {
        time_t now = time(NULL);
        struct tm *t = localtime(&now);
        sprintf(diary->entries[diary->entry_count].date, "%02d-%02d-%04d %02d:%02d:%02d",
            t->tm_mday, t->tm_mon + 1, t->tm_year + 1900, t->tm_hour, t->tm_min, t->tm_sec);

        strncpy(diary->entries[diary->entry_count].content, content, MAX_LENGTH - 1);
        diary->entries[diary->entry_count].content[MAX_LENGTH - 1] = '\0'; // Null terminate
        diary->entry_count++;
        printf("Entry added!\n");
    } else {
        printf("Diary is full, cannot add more entries!\n");
    }
}

void viewEntries(const struct DigitalDiary *diary) {
    if (diary->entry_count == 0) {
        printf("No entries found in the diary. Please add some to view.\n");
        return;
    }
    printf("Diary Entries:\n");
    for (int i = 0; i < diary->entry_count; i++) {
        printf("[%d] Date: %s\nContent: %s\n\n", i + 1, diary->entries[i].date, diary->entries[i].content);
    }
}

void saveDiary(const struct DigitalDiary *diary) {
    FILE *file = fopen(FILENAME, "w");
    if (file) {
        for (int i = 0; i < diary->entry_count; i++) {
            fprintf(file, "%s\n%s\n\n", diary->entries[i].date, diary->entries[i].content);
        }
        fclose(file);
        printf("Diary saved to '%s'\n", FILENAME);
    } else {
        printf("Error opening file for saving!\n");
    }
}

void loadDiary(struct DigitalDiary *diary) {
    FILE *file = fopen(FILENAME, "r");
    if (file) {
        while (fscanf(file, "%[^\n]\n%[^\n]\n\n", diary->entries[diary->entry_count].date, diary->entries[diary->entry_count].content) != EOF) {
            diary->entry_count++;
            if (diary->entry_count >= MAX_ENTRIES) {
                break; // Prevent overflow
            }
        }
        fclose(file);
        printf("Diary loaded from '%s'\n", FILENAME);
    } else {
        printf("No previous diary found, starting fresh.\n");
    }
}

int main() {
    struct DigitalDiary diary;
    initializeDiary(&diary);
    loadDiary(&diary);
    
    int choice;
    char content[MAX_LENGTH];

    while (1) {
        printf("\nWelcome to your Digital Diary!\n");
        printf("1. Add Entry\n");
        printf("2. View Entries\n");
        printf("3. Save Diary\n");
        printf("4. Load Diary\n");
        printf("5. Exit\n");
        printf("Choose an option: ");
        scanf("%d", &choice);
        getchar(); // Consume newline

        switch (choice) {
            case 1:
                printf("Enter your diary entry: ");
                fgets(content, MAX_LENGTH, stdin);
                content[strcspn(content, "\n")] = 0; // Remove newline
                addEntry(&diary, content);
                break;
            case 2:
                viewEntries(&diary);
                break;
            case 3:
                saveDiary(&diary);
                break;
            case 4:
                loadDiary(&diary);
                break;
            case 5:
                saveDiary(&diary); // Save before exiting
                printf("Goodbye!\n");
                exit(0);
            default:
                printf("Invalid option. Please select again.\n");
        }
    }

    return 0;
}