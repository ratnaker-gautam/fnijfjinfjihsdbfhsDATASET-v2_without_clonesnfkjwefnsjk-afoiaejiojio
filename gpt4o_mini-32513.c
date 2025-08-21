//GPT-4o-mini DATASET v1.0 Category: Digital Diary ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ENTRIES 100
#define MAX_LENGTH 256

typedef struct {
    char entry_date[20];
    char entry_content[MAX_LENGTH];
} DiaryEntry;

typedef struct {
    DiaryEntry entries[MAX_ENTRIES];
    int entry_count;
} Diary;

void initialize_diary(Diary *diary) {
    diary->entry_count = 0;
}

void add_entry(Diary *diary) {
    if (diary->entry_count >= MAX_ENTRIES) {
        printf("Diary is full!\n");
        return;
    }

    time_t now = time(NULL);
    struct tm *t = localtime(&now);
    
    snprintf(diary->entries[diary->entry_count].entry_date, sizeof(diary->entries[diary->entry_count].entry_date), 
             "%04d-%02d-%02d %02d:%02d:%02d", 
             t->tm_year + 1900, t->tm_mon + 1, t->tm_mday, t->tm_hour, t->tm_min, t->tm_sec);

    printf("Enter your diary entry: ");
    getchar(); // Clear buffer
    fgets(diary->entries[diary->entry_count].entry_content, sizeof(diary->entries[diary->entry_count].entry_content), stdin);
    
    // Remove newline character
    diary->entries[diary->entry_count].entry_content[strcspn(diary->entries[diary->entry_count].entry_content, "\n")] = 0;

    diary->entry_count++;
    printf("Entry added successfully!\n");
}

void view_entries(Diary *diary) {
    printf("\n--- Your Diary Entries ---\n");
    for (int i = 0; i < diary->entry_count; i++) {
        printf("Date: %s\n", diary->entries[i].entry_date);
        printf("Entry: %s\n", diary->entries[i].entry_content);
        printf("--------------------------\n");
    }
}

void save_diary(Diary *diary) {
    FILE *file = fopen("diary.txt", "w");
    if (file == NULL) {
        printf("Failed to open file for saving!\n");
        return;
    }

    for (int i = 0; i < diary->entry_count; i++) {
        fprintf(file, "%s\n%s\n", diary->entries[i].entry_date, diary->entries[i].entry_content);
    }

    fclose(file);
    printf("Diary saved successfully!\n");
}

void load_diary(Diary *diary) {
    FILE *file = fopen("diary.txt", "r");
    if (file == NULL) {
        printf("No saved diary found!\n");
        return;
    }

    while (fscanf(file, "%19[^\n]\n%255[^\n]\n", diary->entries[diary->entry_count].entry_date,
                  diary->entries[diary->entry_count].entry_content) == 2) {
        diary->entry_count++;
        if (diary->entry_count >= MAX_ENTRIES) break;
    }

    fclose(file);
    printf("Diary loaded successfully!\n");
}

void display_menu() {
    printf("\n--- Diary Menu ---\n");
    printf("1. Add Entry\n");
    printf("2. View Entries\n");
    printf("3. Save Diary\n");
    printf("4. Load Diary\n");
    printf("5. Exit\n");
    printf("Choose an option: ");
}

int main() {
    Diary myDiary;
    initialize_diary(&myDiary);
    load_diary(&myDiary);

    int choice;
    while (1) {
        display_menu();
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                add_entry(&myDiary);
                break;
            case 2:
                view_entries(&myDiary);
                break;
            case 3:
                save_diary(&myDiary);
                break;
            case 4:
                load_diary(&myDiary);
                break;
            case 5:
                printf("Exiting the diary. Goodbye!\n");
                exit(0);
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }

    return 0;
}