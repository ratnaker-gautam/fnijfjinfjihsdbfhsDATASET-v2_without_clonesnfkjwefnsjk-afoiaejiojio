//GEMINI-pro DATASET v1.0 Category: Digital Diary ; Style: minimalist
#include <stdio.h>
#include <string.h>
#include <time.h>

// Entry structure
typedef struct {
    char title[64];
    char* text;
    time_t timestamp;
} Entry;

// Global array of entries
Entry entries[100];
int num_entries = 0;

// Function to add a new entry
void add_entry(char* title, char* text) {
    strcpy(entries[num_entries].title, title);
    entries[num_entries].text = strdup(text);
    entries[num_entries].timestamp = time(NULL);
    num_entries++;
}

// Function to print all entries
void print_entries() {
    for (int i = 0; i < num_entries; i++) {
        printf("%s\n", entries[i].title);
        printf("%s\n", entries[i].text);
        printf("%s\n\n", ctime(&entries[i].timestamp));
    }
}

// Function to delete an entry
void delete_entry(int index) {
    if (index < 0 || index >= num_entries) {
        printf("Invalid index\n");
        return;
    }
    for (int i = index; i < num_entries - 1; i++) {
        entries[i] = entries[i + 1];
    }
    num_entries--;
}

// Function to search for an entry
void search_entry(char* query) {
    for (int i = 0; i < num_entries; i++) {
        if (strstr(entries[i].title, query) != NULL || strstr(entries[i].text, query) != NULL) {
            printf("%s\n", entries[i].title);
            printf("%s\n", entries[i].text);
            printf("%s\n\n", ctime(&entries[i].timestamp));
        }
    }
}

// Main function
int main() {
    // Add some sample entries
    add_entry("My first entry", "This is my first entry in my digital diary.");
    add_entry("My second entry", "This is my second entry in my digital diary.");
    add_entry("My third entry", "This is my third entry in my digital diary.");

    // Print all entries
    print_entries();

    // Delete the second entry
    delete_entry(1);

    // Print all entries
    print_entries();

    // Search for an entry
    search_entry("first");

    return 0;
}