//LLAMA2-13B DATASET v1.0 Category: Digital Diary ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Define a struct to hold the diary entries
typedef struct {
    char date[20];  // Date of the entry (YYYY-MM-DD)
    char entry[100]; // The entry itself (up to 100 characters)
} diary_entry;

// Define an array to store the diary entries
diary_entry entries[10];

// Function to add a new entry to the diary
void add_entry(char *date, char *entry) {
    int i; // Iterator for finding an empty slot

    // Find an empty slot in the array
    for (i = 0; i < 10; i++) {
        if (strlen(entries[i].date) == 0) {
            break;
        }
    }

    // If no empty slots found, wrap around to the beginning of the array
    if (i == 10) {
        i = 0;
    }

    // Set the current date and entry
    strcpy(entries[i].date, date);
    strcpy(entries[i].entry, entry);
}

// Function to display the diary
void display_diary() {
    int i; // Iterator for iterating over the array

    printf("Diary Entries:\n");

    for (i = 0; i < 10; i++) {
        printf("[%s] %s\n", entries[i].date, entries[i].entry);
    }
}

// Function to get the current date and time
void get_date_time() {
    time_t now;
    struct tm current_time;

    // Get the current time
    now = time(NULL);
    localtime_r(&now, &current_time);

    // Set the current date
    char date[20];
    strftime(date, sizeof(date), "%Y-%m-%d", &current_time);

    // Set the current time
    char time[8];
    strftime(time, sizeof(time), "%H:%M:%S", &current_time);

    // Print the current date and time
    printf("Current Date: %s\nCurrent Time: %s\n", date, time);
}

int main() {
    // Initialize the diary array
    for (int i = 0; i < 10; i++) {
        strcpy(entries[i].date, "");
        strcpy(entries[i].entry, "");
    }

    // Display the diary
    display_diary();

    // Get the current date and time
    get_date_time();

    // Add a new entry
    char date[] = "2023-03-15";
    char entry[] = "Went to the park with my dog";
    add_entry(date, entry);

    // Display the diary again
    display_diary();

    return 0;
}