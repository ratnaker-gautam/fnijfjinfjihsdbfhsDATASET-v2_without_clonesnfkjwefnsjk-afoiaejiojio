//GPT-4o-mini DATASET v1.0 Category: Digital Diary ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ENTRIES 100
#define ENTRY_LENGTH 256

typedef struct {
    char entry[ENTRY_LENGTH];
    time_t timestamp;
} DiaryEntry;

typedef struct {
    DiaryEntry entries[MAX_ENTRIES];
    int count;
} Diary;

void initializeDiary(Diary *diary) {
    diary->count = 0;
    printf("A new diary has been forged in the ether of time...\n");
}

void addEntry(Diary *diary) {
    if (diary->count >= MAX_ENTRIES) {
        printf("The pages of this diary have reached their limit!\n");
        return;
    }
    
    printf("Inscribing your thoughts onto the parchment...\n");

    printf("Enter your diary entry: ");
    fgets(diary->entries[diary->count].entry, ENTRY_LENGTH, stdin);
    diary->entries[diary->count].timestamp = time(NULL);
    diary->count++;
    
    printf("Your words are now eternal!\n");
}

void viewEntries(const Diary *diary) {
    printf("Glimpse into the past...\n");

    for (int i = 0; i < diary->count; i++) {
        printf("Entry %d:\n", i + 1);
        printf("Date: %s", ctime(&diary->entries[i].timestamp));
        printf("Content: %s", diary->entries[i].entry);
        printf("-------------------------\n");
    }
}

void saveDiary(const Diary *diary) {
    FILE *file = fopen("diary.txt", "w");
    if (!file) {
        printf("The fates have conspired against saving your diary.\n");
        return;
    }

    for (int i = 0; i < diary->count; i++) {
        fprintf(file, "Entry %d:\n", i + 1);
        fprintf(file, "Date: %s", ctime(&diary->entries[i].timestamp));
        fprintf(file, "Content: %s", diary->entries[i].entry);
        fprintf(file, "-------------------------\n");
    }

    fclose(file);
    printf("Your diary has been sealed and saved in the archives.\n");
}

void loadDiary(Diary *diary) {
    FILE *file = fopen("diary.txt", "r");
    if (!file) {
        printf("There are no records to retrieve from the void.\n");
        return;
    }

    diary->count = 0; // Reset count
    while (fgets(diary->entries[diary->count].entry, ENTRY_LENGTH, file) && diary->count < MAX_ENTRIES) {
        diary->entries[diary->count].timestamp = time(NULL); // Current time for restoration
        diary->count++;
    }

    fclose(file);
    printf("The past has been resurrected from the depths of darkness!\n");
}

void showMenu() {
    printf("=== Digital Diary Menu ===\n");
    printf("1. Add Entry\n");
    printf("2. View Entries\n");
    printf("3. Save Diary\n");
    printf("4. Load Diary\n");
    printf("5. Exit\n");
    printf("=========================\n");
    printf("Choose your fate: ");
}

int main() {
    Diary myDiary;
    initializeDiary(&myDiary);

    int choice;
    while (1) {
        showMenu();
        scanf("%d", &choice);
        getchar(); // Clear newline from input buffer

        switch (choice) {
            case 1:
                addEntry(&myDiary);
                break;
            case 2:
                viewEntries(&myDiary);
                break;
            case 3:
                saveDiary(&myDiary);
                break;
            case 4:
                loadDiary(&myDiary);
                break;
            case 5:
                printf("Closing the diary of dreams...\n");
                return 0;
            default:
                printf("An enigmatic choice; please choose again.\n");
        }
    }

    return 0;
}