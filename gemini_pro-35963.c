//GEMINI-pro DATASET v1.0 Category: Digital Diary ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum length of a diary entry
#define MAX_ENTRY_LENGTH 1024

// Define the maximum number of diary entries
#define MAX_ENTRIES 100

// Define the structure of a diary entry
typedef struct diary_entry {
    char *entry;
    int length;
    struct diary_entry *next;
} diary_entry;

// Define the head of the linked list of diary entries
diary_entry *head = NULL;

// Function to create a new diary entry
diary_entry *create_entry(char *entry) {
    // Allocate memory for the new entry
    diary_entry *new_entry = (diary_entry *)malloc(sizeof(diary_entry));

    // Copy the entry into the new entry
    new_entry->entry = (char *)malloc(strlen(entry) + 1);
    strcpy(new_entry->entry, entry);

    // Set the length of the new entry
    new_entry->length = strlen(entry);

    // Set the next pointer of the new entry to NULL
    new_entry->next = NULL;

    // Return the new entry
    return new_entry;
}

// Function to add a new diary entry to the linked list
void add_entry(diary_entry *entry) {
    // If the linked list is empty, set the head to the new entry
    if (head == NULL) {
        head = entry;
        return;
    }

    // Otherwise, traverse the linked list until we reach the end
    diary_entry *current_entry = head;
    while (current_entry->next != NULL) {
        current_entry = current_entry->next;
    }

    // Set the next pointer of the last entry to the new entry
    current_entry->next = entry;
}

// Function to print a diary entry
void print_entry(diary_entry *entry) {
    // Print the entry
    printf("%s", entry->entry);
}

// Function to print all diary entries
void print_all_entries() {
    // Traverse the linked list of diary entries
    diary_entry *current_entry = head;
    while (current_entry != NULL) {
        // Print the current entry
        print_entry(current_entry);

        // Move to the next entry
        current_entry = current_entry->next;
    }
}

// Function to free the memory allocated for a diary entry
void free_entry(diary_entry *entry) {
    // Free the memory allocated for the entry
    free(entry->entry);
    free(entry);
}

// Function to free the memory allocated for all diary entries
void free_all_entries() {
    // Traverse the linked list of diary entries
    diary_entry *current_entry = head;
    while (current_entry != NULL) {
        // Free the memory allocated for the current entry
        diary_entry *next_entry = current_entry->next;
        free_entry(current_entry);
        current_entry = next_entry;
    }
}

// Main function
int main() {
    // Create a new diary entry
    diary_entry *entry1 = create_entry("Dear diary,\n\nToday was a great day! I went to the park with my friends and we had a lot of fun. We played on the swings, the slide, and the see-saw. I also got to eat a delicious ice cream cone. I love spending time with my friends!\n\nLove,\n[Your name]");

    // Add the new diary entry to the linked list
    add_entry(entry1);

    // Create another new diary entry
    diary_entry *entry2 = create_entry("Dear diary,\n\nToday was a tough day. I had a fight with my best friend. I'm not sure what to do. I feel really sad and alone.\n\nLove,\n[Your name]");

    // Add the new diary entry to the linked list
    add_entry(entry2);

    // Print all diary entries
    print_all_entries();

    // Free the memory allocated for all diary entries
    free_all_entries();

    return 0;
}