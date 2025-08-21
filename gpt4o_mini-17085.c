//GPT-4o-mini DATASET v1.0 Category: Digital Diary ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ENTRIES 100
#define MAX_LENGTH 256

typedef struct {
    char entry[MAX_LENGTH];
} DiaryEntry;

typedef struct {
    DiaryEntry entries[MAX_ENTRIES];
    int count;
} Diary;

void addEntry(Diary *diary) {
    if (diary->count >= MAX_ENTRIES) {
        printf("Diary is full! Cannot add more entries.\n");
        return;
    }
    printf("Enter your diary entry: ");
    getchar(); // clear newline from buffer
    fgets(diary->entries[diary->count].entry, MAX_LENGTH, stdin);
    // Remove newline character from the entry
    diary->entries[diary->count].entry[strcspn(diary->entries[diary->count].entry, "\n")] = 0;
    diary->count++;
    printf("Entry added successfully!\n");
}

void viewEntries(Diary *diary) {
    if (diary->count == 0) {
        printf("No entries in the diary.\n");
        return;
    }
    printf("----- Diary Entries -----\n");
    for (int i = 0; i < diary->count; i++) {
        printf("%d: %s\n", i + 1, diary->entries[i].entry);
    }
    printf("-------------------------\n");
}

void deleteEntry(Diary *diary) {
    if (diary->count == 0) {
        printf("No entries to delete.\n");
        return;
    }
    int index;
    printf("Enter the entry number to delete (1-%d): ", diary->count);
    scanf("%d", &index);
    if (index < 1 || index > diary->count) {
        printf("Invalid entry number.\n");
        return;
    }
    for (int i = index - 1; i < diary->count - 1; i++) {
        diary->entries[i] = diary->entries[i + 1];
    }
    diary->count--;
    printf("Entry deleted successfully!\n");
}

void displayShape(int option) {
    switch (option) {
        case 1: // Square shape
            printf("######\n");
            printf("#    #\n");
            printf("#    #\n");
            printf("######\n");
            break;
        case 2: // Circle shape
            printf("  **  \n");
            printf(" *  * \n");
            printf("*    *\n");
            printf(" *  * \n");
            printf("  **  \n");
            break;
        case 3: // Triangle shape
            printf("   *   \n");
            printf("  * *  \n");
            printf(" *   * \n");
            printf("*******\n");
            break;
        default:
            printf("Invalid shape option!\n");
    }
}

int main() {
    Diary diary = {{0}, 0};
    int choice, shapeChoice;

    while (1) {
        printf("\n--- Digital Diary ---\n");
        printf("1. Add Entry\n");
        printf("2. View Entries\n");
        printf("3. Delete Entry\n");
        printf("4. Change Shape\n");
        printf("5. Exit\n");
        printf("Choose an option: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addEntry(&diary);
                break;
            case 2:
                viewEntries(&diary);
                break;
            case 3:
                deleteEntry(&diary);
                break;
            case 4:
                printf("Choose a shape (1. Square, 2. Circle, 3. Triangle): ");
                scanf("%d", &shapeChoice);
                displayShape(shapeChoice);
                break;
            case 5:
                printf("Exiting Diary. Goodbye!\n");
                exit(0);
            default:
                printf("Invalid option! Please try again.\n");
        }
    }

    return 0;
}