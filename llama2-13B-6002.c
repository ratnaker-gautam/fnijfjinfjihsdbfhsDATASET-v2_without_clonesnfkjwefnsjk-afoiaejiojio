//LLAMA2-13B DATASET v1.0 Category: Digital Diary ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define DIARY_SIZE 500
#define DAY_SIZE 30

struct diary_entry {
    char date[30];
    char entry[500];
};

struct diary {
    struct diary_entry entries[DIARY_SIZE];
    int curr_entry;
};

int main() {
    struct diary diary;
    int choice;

    // Initialize diary
    for (int i = 0; i < DIARY_SIZE; i++) {
        diary.entries[i].date[0] = '\0';
        diary.entries[i].entry[0] = '\0';
    }
    diary.curr_entry = 0;

    // Main loop
    while (1) {
        // Display current date and entry
        printf("Current Date: %s\n", diary.entries[diary.curr_entry].date);
        printf("Current Entry: %s\n", diary.entries[diary.curr_entry].entry);

        // Ask user for choice
        printf("Choose an option (1-4): ");
        scanf("%d", &choice);

        // Handle user choice
        switch (choice) {
            case 1:
                // Add new entry
                printf("Enter date (format: mm/dd/yyyy): ");
                fgets(diary.entries[diary.curr_entry].date, DAY_SIZE, stdin);
                printf("Enter entry: ");
                fgets(diary.entries[diary.curr_entry].entry, 500, stdin);
                diary.curr_entry++;
                break;

            case 2:
                // Edit current entry
                printf("Edit current entry: ");
                fgets(diary.entries[diary.curr_entry].entry, 500, stdin);
                break;

            case 3:
                // Delete current entry
                diary.curr_entry--;
                break;

            case 4:
                // Quit
                return 0;
        }
    }

    return 0;
}