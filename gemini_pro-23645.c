//GEMINI-pro DATASET v1.0 Category: Digital Diary ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Declare the diary structure
typedef struct diary {
    char date[11];
    char time[9];
    char entry[1024];
} diary;

// Declare the diary array
diary diary_array[100];

// Declare the current diary index
int current_diary_index = 0;

// Declare the current date and time
char current_date[11];
char current_time[9];

// Get the current date and time
void get_current_date_and_time() {
    time_t t = time(NULL);
    struct tm *tm = localtime(&t);
    strftime(current_date, sizeof(current_date), "%Y-%m-%d", tm);
    strftime(current_time, sizeof(current_time), "%H:%M:%S", tm);
}

// Add a new diary entry
void add_diary_entry() {
    // Get the current date and time
    get_current_date_and_time();

    // Copy the current date and time to the diary entry
    strcpy(diary_array[current_diary_index].date, current_date);
    strcpy(diary_array[current_diary_index].time, current_time);

    // Get the diary entry from the user
    printf("Enter your diary entry: ");
    fgets(diary_array[current_diary_index].entry, sizeof(diary_array[current_diary_index].entry), stdin);

    // Increment the current diary index
    current_diary_index++;
}

// View a diary entry
void view_diary_entry(int index) {
    // Print the diary entry
    printf("Date: %s\n", diary_array[index].date);
    printf("Time: %s\n", diary_array[index].time);
    printf("Entry: %s\n", diary_array[index].entry);
}

// Edit a diary entry
void edit_diary_entry(int index) {
    // Get the diary entry from the user
    printf("Enter your new diary entry: ");
    fgets(diary_array[index].entry, sizeof(diary_array[index].entry), stdin);
}

// Delete a diary entry
void delete_diary_entry(int index) {
    // Shift the diary entries after the deleted entry to the left
    for (int i = index; i < current_diary_index; i++) {
        diary_array[i] = diary_array[i + 1];
    }

    // Decrement the current diary index
    current_diary_index--;
}

// Print the diary menu
void print_diary_menu() {
    printf("1. Add a new diary entry\n");
    printf("2. View a diary entry\n");
    printf("3. Edit a diary entry\n");
    printf("4. Delete a diary entry\n");
    printf("5. Exit\n");
}

// Get the user's choice from the diary menu
int get_user_choice() {
    int choice;
    printf("Enter your choice: ");
    scanf("%d", &choice);
    return choice;
}

// Main function
int main() {
    // Print the diary menu
    print_diary_menu();

    // Get the user's choice
    int choice = get_user_choice();

    // While the user does not choose to exit
    while (choice != 5) {
        // Switch on the user's choice
        switch (choice) {
            case 1:
                // Add a new diary entry
                add_diary_entry();
                break;
            case 2:
                // View a diary entry
                int index;
                printf("Enter the index of the diary entry you want to view: ");
                scanf("%d", &index);
                view_diary_entry(index);
                break;
            case 3:
                // Edit a diary entry
                printf("Enter the index of the diary entry you want to edit: ");
                scanf("%d", &index);
                edit_diary_entry(index);
                break;
            case 4:
                // Delete a diary entry
                printf("Enter the index of the diary entry you want to delete: ");
                scanf("%d", &index);
                delete_diary_entry(index);
                break;
        }

        // Print the diary menu
        print_diary_menu();

        // Get the user's choice
        choice = get_user_choice();
    }

    return 0;
}