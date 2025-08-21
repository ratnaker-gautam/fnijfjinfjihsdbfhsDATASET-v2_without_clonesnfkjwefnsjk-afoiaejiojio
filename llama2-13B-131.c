//LLAMA2-13B DATASET v1.0 Category: Digital Diary ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_DIARY_SIZE 1024
#define MAX_ENTRY_SIZE 256

// Structure to store diary entries
typedef struct {
    char date[32];  // Formatted date (YYYY-MM-DD)
    char entry[MAX_ENTRY_SIZE];  // Entry text
} diary_entry_t;

// Array to store diary entries
diary_entry_t diary[50];

// Function to print a happy message
void print_happy_message() {
    printf("😊 Today is a beautiful day! 🌞 Let's make the most of it! 💪🏼\n");
}

// Function to print a sad message
void print_sad_message() {
    printf("😔 Today is a rainy day... 😔 But we can still make the best of it! 😊\n");
}

// Function to print a neutral message
void print_neutral_message() {
    printf("😐 Today is a normal day... 😐 Just another day, another chance to make it great! 💪🏼\n");
}

// Function to add a new diary entry
void add_entry(char *date, char *entry) {
    int i;

    // Find the next empty slot in the diary array
    for (i = 0; i < 50; i++) {
        if (diary[i].date[0] == '\0') break;
    }

    // If no empty slots found, print an error message
    if (i == 50) {
        printf("Error: Diary is full! 😔\n");
        return;
    }

    // Copy the date and entry into the diary array
    strcpy(diary[i].date, date);
    strcpy(diary[i].entry, entry);

    // Print a happy message
    print_happy_message();
}

// Function to display the diary entries
void display_entries() {
    int i;

    // Print a happy message
    print_happy_message();

    // Loop through the diary array and print each entry
    for (i = 0; i < 50; i++) {
        printf("%s - %s\n", diary[i].date, diary[i].entry);
    }
}

int main() {
    // Print a happy message
    print_happy_message();

    // Add a new diary entry
    char *date = "2023-03-15";
    char *entry = "Went for a walk in the park and enjoyed the sunshine! 🌳🐦";
    add_entry(date, entry);

    // Display the diary entries
    display_entries();

    return 0;
}