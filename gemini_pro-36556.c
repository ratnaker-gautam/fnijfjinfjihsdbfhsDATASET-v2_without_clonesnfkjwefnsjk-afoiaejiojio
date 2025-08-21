//GEMINI-pro DATASET v1.0 Category: Digital Diary ; Style: lively
#include <stdio.h>
#include <stdlib.h>

// Diary entry structure
typedef struct {
    char date[11];
    char title[50];
    char entry[2000];
} DiaryEntry;

// Function to add a new entry to the diary
void add_entry(DiaryEntry *diary, int *num_entries) {
    printf("\nEnter the date (YYYY-MM-DD): ");
    scanf("%s", diary[*num_entries].date);

    printf("\nEnter the title of the entry: ");
    scanf(" %[^\n]", diary[*num_entries].title);

    printf("\nEnter the entry: ");
    scanf(" %[^\n]", diary[*num_entries].entry);

    (*num_entries)++;
}

// Function to view an existing entry in the diary
void view_entry(DiaryEntry *diary, int *num_entries) {
    int entry_num;

    printf("\nEnter the number of the entry you want to view: ");
    scanf("%d", &entry_num);

    if (entry_num < 1 || entry_num > *num_entries) {
        printf("Invalid entry number!\n");
        return;
    }

    printf("\nDate: %s\n", diary[entry_num - 1].date);
    printf("Title: %s\n", diary[entry_num - 1].title);
    printf("Entry: %s\n", diary[entry_num - 1].entry);
}

// Function to edit an existing entry in the diary
void edit_entry(DiaryEntry *diary, int *num_entries) {
    int entry_num;

    printf("\nEnter the number of the entry you want to edit: ");
    scanf("%d", &entry_num);

    if (entry_num < 1 || entry_num > *num_entries) {
        printf("Invalid entry number!\n");
        return;
    }

    printf("\nEnter the new date (YYYY-MM-DD): ");
    scanf("%s", diary[entry_num - 1].date);

    printf("\nEnter the new title of the entry: ");
    scanf(" %[^\n]", diary[entry_num - 1].title);

    printf("\nEnter the new entry: ");
    scanf(" %[^\n]", diary[entry_num - 1].entry);
}

// Function to delete an existing entry in the diary
void delete_entry(DiaryEntry *diary, int *num_entries) {
    int entry_num;

    printf("\nEnter the number of the entry you want to delete: ");
    scanf("%d", &entry_num);

    if (entry_num < 1 || entry_num > *num_entries) {
        printf("Invalid entry number!\n");
        return;
    }

    // Shift all the entries after the deleted entry to the left
    for (int i = entry_num - 1; i < *num_entries - 1; i++) {
        diary[i] = diary[i + 1];
    }

    (*num_entries)--;
}

// Main function
int main() {
    DiaryEntry diary[100]; // Array to store the diary entries
    int num_entries = 0; // Number of entries in the diary

    int choice; // User's choice

    while (1) {
        printf("\nDigital Diary\n");
        printf("1. Add a new entry\n");
        printf("2. View an entry\n");
        printf("3. Edit an entry\n");
        printf("4. Delete an entry\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                add_entry(diary, &num_entries);
                break;
            case 2:
                view_entry(diary, &num_entries);
                break;
            case 3:
                edit_entry(diary, &num_entries);
                break;
            case 4:
                delete_entry(diary, &num_entries);
                break;
            case 5:
                exit(0);
            default:
                printf("Invalid choice!\n");
        }
    }

    return 0;
}