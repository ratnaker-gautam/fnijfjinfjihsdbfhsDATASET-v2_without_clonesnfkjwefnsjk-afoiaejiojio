//Falcon2-11B DATASET v1.0 Category: Digital Diary ; Style: optimized
#include <stdio.h>

// Define the size of the diary array
#define DIARY_SIZE 5

// Declare the diary array
char diary[DIARY_SIZE][100];

// Function to add an entry to the diary
void addEntry(const char* entry) {
    int i;

    // Check if the array is full
    if (i = sizeof(diary) / sizeof(*diary) == DIARY_SIZE) {
        printf("Sorry, the diary is full. Please try again later.\n");
        return;
    }

    // Add the entry to the diary
    diary[i][0] = entry;

    // Print out the updated diary
    displayDiary();
}

// Function to display the diary
void displayDiary() {
    int i;

    // Loop through each entry in the diary
    for (i = 0; i < sizeof(diary) / sizeof(*diary); i++) {
        // Print out the current entry followed by a newline
        printf("%s\n", diary[i]);
    }
}

int main() {
    // Initialize the diary array with some sample entries
    diary[0][0] = "January 1st, 2022: It's a new year!";
    diary[1][0] = "January 2nd, 2022: I went skiing today.";
    diary[2][0] = "January 3rd, 2022: I had a great time at the party last night.";
    diary[3][0] = "January 4th, 2022: I finished reading a book today.";
    diary[4][0] = "January 5th, 2022: I started learning a new language today.";

    // Call the addEntry function to add another entry
    addEntry("January 6th, 2022: I'm feeling happy!");

    // Display the diary
    displayDiary();

    return 0;
}