//Code Llama-13B DATASET v1.0 Category: Digital Diary ; Style: innovative
/*
 * Digital Diary
 * A unique C program that allows users to create and maintain a personal diary.
 *
 * Written by [Your Name]
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Struct to store diary entry information
struct diary_entry {
    char title[100];
    char body[1000];
    time_t timestamp;
};

// Function to add a new diary entry
void add_entry(struct diary_entry *entry) {
    // Get user input for title and body
    printf("Enter title: ");
    scanf("%s", entry->title);
    printf("Enter body: ");
    scanf("%s", entry->body);

    // Set timestamp
    entry->timestamp = time(NULL);
}

// Function to view a diary entry
void view_entry(struct diary_entry *entry) {
    // Print entry title and body
    printf("Title: %s\n", entry->title);
    printf("Body: %s\n", entry->body);
}

// Function to list all diary entries
void list_entries(struct diary_entry *entries, int num_entries) {
    // Print title and timestamp for each entry
    for (int i = 0; i < num_entries; i++) {
        printf("Title: %s\n", entries[i].title);
        printf("Timestamp: %s\n", ctime(&entries[i].timestamp));
        printf("\n");
    }
}

// Function to delete a diary entry
void delete_entry(struct diary_entry *entries, int num_entries) {
    // Prompt user for entry number to delete
    int entry_num;
    printf("Enter entry number to delete: ");
    scanf("%d", &entry_num);

    // Check if entry number is valid
    if (entry_num < 0 || entry_num >= num_entries) {
        printf("Invalid entry number.\n");
        return;
    }

    // Delete entry
    for (int i = entry_num; i < num_entries - 1; i++) {
        entries[i] = entries[i + 1];
    }
    num_entries--;
}

int main() {
    // Create an array of diary entries
    struct diary_entry entries[10];
    int num_entries = 0;

    // Menu options
    char option;
    do {
        printf("1. Add new entry\n");
        printf("2. View entry\n");
        printf("3. List all entries\n");
        printf("4. Delete entry\n");
        printf("5. Quit\n");
        scanf("%c", &option);

        switch (option) {
            case '1':
                add_entry(&entries[num_entries]);
                num_entries++;
                break;
            case '2':
                printf("Enter entry number to view: ");
                int entry_num;
                scanf("%d", &entry_num);
                view_entry(&entries[entry_num]);
                break;
            case '3':
                list_entries(entries, num_entries);
                break;
            case '4':
                delete_entry(entries, num_entries);
                break;
            case '5':
                return 0;
        }
    } while (option != '5');

    return 0;
}