//LLAMA2-13B DATASET v1.0 Category: Digital Diary ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ENTRIES 100
#define ENTRY_LENGTH 256

struct entry {
    char date[20];
    char subject[50];
    char text[256];
};

int main() {
    setbuf(stdout, NULL);

    // Initialize the diary
    struct entry diary[MAX_ENTRIES];
    int curr_entry = 0;

    // Welcome message
    printf("Welcome to your digital diary!\n");

    // Main loop
    while (1) {
        // Ask the user for a new entry
        printf("What would you like to write today? ");
        char line[ENTRY_LENGTH];
        fgets(line, ENTRY_LENGTH, stdin);

        // Check if the user wants to add a new entry
        if (strcmp(line, "new entry") == 0) {
            // Get the user's input for the entry date and subject
            printf("Enter the date (mm/dd/yy): ");
            char date[20];
            fgets(date, 20, stdin);
            printf("Enter the subject: ");
            char subject[50];
            fgets(subject, 50, stdin);

            // Add the new entry to the diary
            strcpy(diary[curr_entry].date, date);
            strcpy(diary[curr_entry].subject, subject);
            strcpy(diary[curr_entry].text, line);
            curr_entry++;

            // Check if we need to wrap to a new line
            if (curr_entry >= MAX_ENTRIES) {
                printf("Wrapping to a new line...\n");
                curr_entry = 0;
            }
        }

        // Print the current entry
        printf("--- %s (%s) ---\n", diary[curr_entry].subject, diary[curr_entry].date);
        printf("%s\n", diary[curr_entry].text);

        // Give the user the option to edit the current entry
        printf("Would you like to edit this entry? (y/n): ");
        char edit[2];
        fgets(edit, 2, stdin);
        if (edit[0] == 'y') {
            // Ask the user for the edit text
            printf("Enter the edit text: ");
            char edit_text[256];
            fgets(edit_text, 256, stdin);

            // Replace the current entry text with the edit text
            strcpy(diary[curr_entry].text, edit_text);
        }
    }

    // Exit the program
    printf("Thank you for using your digital diary! Goodbye! \n");
    return 0;
}