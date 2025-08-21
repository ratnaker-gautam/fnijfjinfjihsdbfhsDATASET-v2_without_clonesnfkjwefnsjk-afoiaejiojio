//GPT-4o-mini DATASET v1.0 Category: Digital Diary ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ENTRIES 100
#define ENTRY_LENGTH 256

typedef struct {
    char entries[MAX_ENTRIES][ENTRY_LENGTH];
    int count;
} Diary;

// Function prototypes
void add_entry(Diary *diary);
void view_entries(const Diary *diary);
void delete_entry(Diary *diary);
void display_menu();
void clear_buffer();

int main() {
    Diary myDiary;
    myDiary.count = 0;
    int choice;

    while (1) {
        display_menu();
        printf("Enter your choice: ");
        scanf("%d", &choice);
        clear_buffer(); // Clear the newline character from input buffer
        
        switch (choice) {
            case 1:
                add_entry(&myDiary);
                break;
            case 2:
                view_entries(&myDiary);
                break;
            case 3:
                delete_entry(&myDiary);
                break;
            case 4:
                printf("Thank you for using the diary! Bye!\n");
                return 0;
            default:
                printf("Invalid choice! Please try again.\n");
        }
    }
}

void add_entry(Diary *diary) {
    if (diary->count >= MAX_ENTRIES) {
        printf("Diary is full! Can't add more entries.\n");
        return;
    }

    printf("Enter your diary entry: ");
    fgets(diary->entries[diary->count], ENTRY_LENGTH, stdin);
    // Replace newline character with null terminator if it's in the entry
    diary->entries[diary->count][strcspn(diary->entries[diary->count], "\n")] = 0;
    diary->count += 1;
    printf("Entry added successfully!\n");
}

void view_entries(const Diary *diary) {
    if (diary->count == 0) {
        printf("No entries to display!\n");
        return;
    }

    printf("Your Diary Entries:\n");
    for (int i = 0; i < diary->count; i++) {
        printf("%d: %s\n", i + 1, diary->entries[i]);
    }
}

void delete_entry(Diary *diary) {
    if (diary->count == 0) {
        printf("No entries to delete!\n");
        return;
    }

    int entry_number;
    printf("Enter the entry number to delete: ");
    scanf("%d", &entry_number);
    clear_buffer(); // Clear the newline character from input buffer

    if (entry_number < 1 || entry_number > diary->count) {
        printf("Invalid entry number!\n");
        return;
    }

    for (int i = entry_number - 1; i < diary->count - 1; i++) {
        strcpy(diary->entries[i], diary->entries[i + 1]);
    }
    diary->count -= 1;
    printf("Entry deleted successfully!\n");
}

void display_menu() {
    printf("\n--- Digital Diary Menu ---\n");
    printf("1. Add Entry\n");
    printf("2. View Entries\n");
    printf("3. Delete Entry\n");
    printf("4. Exit\n");
}

void clear_buffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {}
}