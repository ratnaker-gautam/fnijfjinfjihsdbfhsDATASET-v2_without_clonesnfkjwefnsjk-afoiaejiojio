//GPT-4o-mini DATASET v1.0 Category: Digital Diary ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ENTRIES 100
#define ENTRY_LENGTH 256
#define DATE_LENGTH 20

typedef struct {
    char date[DATE_LENGTH];
    char entry[ENTRY_LENGTH];
} DiaryEntry;

typedef struct {
    DiaryEntry entries[MAX_ENTRIES];
    int count;
} DigitalDiary;

void initializeDiary(DigitalDiary *diary) {
    diary->count = 0;
}

void addEntry(DigitalDiary *diary) {
    if (diary->count >= MAX_ENTRIES) {
        printf("Your diary is full, my love. Can't add more entries.\n");
        return;
    }

    time_t t;
    time(&t);
    struct tm *tm_info = localtime(&t);
    strftime(diary->entries[diary->count].date, DATE_LENGTH, "%Y-%m-%d %H:%M:%S", tm_info);

    printf("Write your thoughts, my heart:\n");
    getchar(); // clear buffer
    fgets(diary->entries[diary->count].entry, ENTRY_LENGTH, stdin);
    diary->entries[diary->count].entry[strcspn(diary->entries[diary->count].entry, "\n")] = 0; // Remove newline

    diary->count++;
    
    printf("Your thoughts have been captured in time, dear.\n");
}

void viewEntries(DigitalDiary *diary) {
    if (diary->count == 0) {
        printf("The pages of our story are blank... Care to add a tale?\n");
        return;
    }

    printf("Here are your cherished moments, love:\n");
    for (int i = 0; i < diary->count; i++) {
        printf("%s: %s\n", diary->entries[i].date, diary->entries[i].entry);
    }
}

void saveDiary(DigitalDiary *diary) {
    FILE *file = fopen("digital_diary.txt", "w");
    if (file == NULL) {
        printf("Oh no! Our memories couldn't be saved. Please try again.\n");
        return;
    }
    
    for (int i = 0; i < diary->count; i++) {
        fprintf(file, "%s: %s\n", diary->entries[i].date, diary->entries[i].entry);
    }

    fclose(file);
    printf("Our memories have been sealed away gently, until we wish to revisit them.\n");
}

void loadDiary(DigitalDiary *diary) {
    FILE *file = fopen("digital_diary.txt", "r");
    if (file == NULL) {
        printf("It seems we have no past, dear. But we can build our future together.\n");
        return;
    }

    while (fgets(diary->entries[diary->count].entry, ENTRY_LENGTH, file) && diary->count < MAX_ENTRIES) {
        sscanf(diary->entries[diary->count].entry, "%[^:]: %[^\n]", diary->entries[diary->count].date, diary->entries[diary->count].entry);
        diary->count++;
    }

    fclose(file);
    printf("Let us walk down memory lane, my love. All memories loaded.\n");
}

void displayMenu() {
    printf("\nWelcome to Your Digital Diary, sweetheart!\n");
    printf("1. Add Entry\n");
    printf("2. View Entries\n");
    printf("3. Save Diary\n");
    printf("4. Load Diary\n");
    printf("5. Exit\n");
    printf("Please choose an option: ");
}

int main() {
    DigitalDiary diary;
    initializeDiary(&diary);

    loadDiary(&diary);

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
                saveDiary(&diary);
                break;
            case 4:
                loadDiary(&diary);
                break;
            case 5:
                printf("Until we meet again in our dreams, my love.\n");
                exit(0);
            default:
                printf("Only the stars know that choice, darling. Please select a valid option.\n");
                break;
        }
    }

    return 0;
}