//LLAMA2-13B DATASET v1.0 Category: Digital Diary ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

// Define the diary structure
typedef struct {
    char date[20];  // Date of the entry (YYYY-MM-DD)
    char entry[100]; // Entry text
    int rating;     // Rating (1-5)
} diary_t;

// Define the diary array
diary_t diaries[5];

// Function to add a new diary entry
void add_entry(char *date, char *entry, int rating) {
    int i;
    for (i = 0; i < 5; i++) {
        if (strcmp(diaries[i].date, "") == 0) break; // If no entries yet, use the first slot
    }
    if (i == 5) { // If the array is full, wrap around to the beginning
        i = 0;
    }
    strcpy(diaries[i].date, date);
    strcpy(diaries[i].entry, entry);
    diaries[i].rating = rating;
}

// Function to display the diary entries
void display_entries() {
    int i;
    for (i = 0; i < 5; i++) {
        printf("%4d - %s (%d/%d)\n", i + 1, diaries[i].date, diaries[i].rating, 5);
    }
}

// Function to delete the oldest diary entry
void delete_oldest() {
    int i, oldest = 0;
    for (i = 1; i < 5; i++) {
        if (diaries[i].rating < diaries[oldest].rating) {
            oldest = i;
        }
    }
    if (oldest != 0) {
        strcpy(diaries[oldest].date, "");
        strcpy(diaries[oldest].entry, "");
        diaries[oldest].rating = 0;
    }
}

int main() {
    // Add some diary entries
    add_entry("2023-02-10", "Went to the park with my dog", 4);
    add_entry("2023-02-11", "Ran 5K in the morning", 3);
    add_entry("2023-02-12", "Had a nice dinner with friends", 4);
    add_entry("2023-02-13", "Went to the movies", 2);
    add_entry("2023-02-14", "Slept in late and watched TV", 1);

    // Display the diary entries
    display_entries();

    // Delete the oldest entry
    delete_oldest();

    return 0;
}