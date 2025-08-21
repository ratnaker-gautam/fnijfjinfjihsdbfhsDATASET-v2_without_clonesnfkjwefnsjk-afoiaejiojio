//GEMINI-pro DATASET v1.0 Category: Digital Diary ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum length of a diary entry
#define MAX_ENTRY_LENGTH 1024

// Define the structure of a diary entry
struct DiaryEntry {
    char date[11];
    char time[6];
    char entry[MAX_ENTRY_LENGTH];
};

// Define the array of diary entries
struct DiaryEntry diary[10];

// Define the current index of the diary entry
int current_index = 0;

// Function to add a new diary entry
void add_entry(char *date, char *time, char *entry) {
    // Check if the diary is full
    if (current_index >= 10) {
        printf("The diary is full. Please delete some entries before adding a new one.\n");
        return;
    }

    // Copy the date, time, and entry into the diary
    strcpy(diary[current_index].date, date);
    strcpy(diary[current_index].time, time);
    strcpy(diary[current_index].entry, entry);

    // Increment the current index
    current_index++;
}

// Function to delete a diary entry
void delete_entry(int index) {
    // Check if the index is valid
    if (index < 0 || index >= current_index) {
        printf("Invalid index. Please enter a valid index.\n");
        return;
    }

    // Shift the entries after the deleted entry to the left
    for (int i = index; i < current_index - 1; i++) {
        diary[i] = diary[i + 1];
    }

    // Decrement the current index
    current_index--;
}

// Function to print a diary entry
void print_entry(int index) {
    // Check if the index is valid
    if (index < 0 || index >= current_index) {
        printf("Invalid index. Please enter a valid index.\n");
        return;
    }

    // Print the date, time, and entry
    printf("Date: %s\n", diary[index].date);
    printf("Time: %s\n", diary[index].time);
    printf("Entry: %s\n", diary[index].entry);
}

// Function to list all diary entries
void list_entries() {
    // Print the header
    printf("Diary Entries:\n");

    // Print each entry
    for (int i = 0; i < current_index; i++) {
        printf("%d. ", i + 1);
        print_entry(i);
        printf("\n");
    }
}

// Function to search for a diary entry
void search_entries(char *keyword) {
    // Print the header
    printf("Search Results:\n");

    // Search for the keyword in each entry
    for (int i = 0; i < current_index; i++) {
        if (strstr(diary[i].entry, keyword) != NULL) {
            // Print the entry
            print_entry(i);
            printf("\n");
        }
    }
}

// Main function
int main() {
    // Add some sample diary entries
    add_entry("2023-02-14", "09:00", "My Dearest, Today is Valentine's Day and I am filled with an overwhelming sense of love and gratitude for you. You are my soulmate, my best friend, and the love of my life. I cherish every moment we spend together and I can't wait to spend the rest of my life with you.");
    add_entry("2023-03-08", "12:00", "I miss you so much, my love. I wish I could be with you right now, holding you in my arms and telling you how much I care. The distance between us is unbearable, but I know that our love will overcome any obstacle.");
    add_entry("2023-04-15", "18:00", "Today was a special day. We went on a picnic in the park and shared a romantic dinner by the lake. I felt like I was living in a dream. I am so lucky to have you in my life.");

    // List all diary entries
    list_entries();

    // Search for a diary entry containing the keyword "love"
    search_entries("love");

    return 0;
}