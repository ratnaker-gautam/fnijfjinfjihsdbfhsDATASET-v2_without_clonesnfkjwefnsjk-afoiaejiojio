//GEMINI-pro DATASET v1.0 Category: Digital Diary ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define DIARY_SIZE 100
#define PASSWORD_SIZE 16

// Entry structure
typedef struct {
    char date[11];
    char time[9];
    char entry[DIARY_SIZE];
} Entry;

// Diary structure
typedef struct {
    char password[PASSWORD_SIZE];
    Entry entries[100];
    int num_entries;
} Diary;

// Function to add an entry to the diary
void add_entry(Diary *diary) {
    // Get the date and time
    time_t now = time(NULL);
    struct tm *t = localtime(&now);
    strftime(diary->entries[diary->num_entries].date, sizeof(diary->entries[diary->num_entries].date), "%Y-%m-%d", t);
    strftime(diary->entries[diary->num_entries].time, sizeof(diary->entries[diary->num_entries].time), "%H:%M:%S", t);

    // Get the entry
    printf("Enter your entry:\n");
    scanf("%s", diary->entries[diary->num_entries].entry);

    // Increment the number of entries
    diary->num_entries++;
}

// Function to view an entry from the diary
void view_entry(Diary *diary, int index) {
    // Check if the index is valid
    if (index < 0 || index >= diary->num_entries) {
        printf("Invalid index.\n");
        return;
    }

    // Print the entry
    printf("Date: %s\n", diary->entries[index].date);
    printf("Time: %s\n", diary->entries[index].time);
    printf("Entry: %s\n", diary->entries[index].entry);
}

// Function to delete an entry from the diary
void delete_entry(Diary *diary, int index) {
    // Check if the index is valid
    if (index < 0 || index >= diary->num_entries) {
        printf("Invalid index.\n");
        return;
    }

    // Shift the entries down to fill the gap
    for (int i = index; i < diary->num_entries - 1; i++) {
        diary->entries[i] = diary->entries[i + 1];
    }

    // Decrement the number of entries
    diary->num_entries--;
}

// Function to save the diary to a file
void save_diary(Diary *diary, char *filename) {
    // Open the file
    FILE *file = fopen(filename, "w");
    if (file == NULL) {
        printf("Error opening file.\n");
        return;
    }

    // Write the password to the file
    fprintf(file, "%s\n", diary->password);

    // Write the number of entries to the file
    fprintf(file, "%d\n", diary->num_entries);

    // Write the entries to the file
    for (int i = 0; i < diary->num_entries; i++) {
        fprintf(file, "%s\n", diary->entries[i].date);
        fprintf(file, "%s\n", diary->entries[i].time);
        fprintf(file, "%s\n", diary->entries[i].entry);
    }

    // Close the file
    fclose(file);
}

// Function to load the diary from a file
void load_diary(Diary *diary, char *filename) {
    // Open the file
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return;
    }

    // Read the password from the file
    fscanf(file, "%s", diary->password);

    // Read the number of entries from the file
    fscanf(file, "%d", &diary->num_entries);

    // Read the entries from the file
    for (int i = 0; i < diary->num_entries; i++) {
        fscanf(file, "%s", diary->entries[i].date);
        fscanf(file, "%s", diary->entries[i].time);
        fscanf(file, "%s", diary->entries[i].entry);
    }

    // Close the file
    fclose(file);
}

// Main function
int main() {
    // Create a new diary
    Diary diary;

    // Set the password
    printf("Enter a password for your diary:\n");
    scanf("%s", diary.password);

    // Load the diary from a file
    load_diary(&diary, "diary.txt");

    // Loop forever
    while (1) {
        // Print the menu
        printf("1. Add an entry\n");
        printf("2. View an entry\n");
        printf("3. Delete an entry\n");
        printf("4. Save the diary\n");
        printf("5. Load the diary\n");
        printf("6. Quit\n");

        // Get the user's choice
        int choice;
        scanf("%d", &choice);

        // Perform the user's choice
        switch (choice) {
            case 1:
                add_entry(&diary);
                break;
            case 2:
                int index;
                printf("Enter the index of the entry you want to view:\n");
                scanf("%d", &index);
                view_entry(&diary, index);
                break;
            case 3:
                printf("Enter the index of the entry you want to delete:\n");
                scanf("%d", &index);
                delete_entry(&diary, index);
                break;
            case 4:
                save_diary(&diary, "diary.txt");
                break;
            case 5:
                load_diary(&diary, "diary.txt");
                break;
            case 6:
                return 0;
            default:
                printf("Invalid choice.\n");
        }
    }

    return 0;
}