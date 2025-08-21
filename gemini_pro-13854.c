//GEMINI-pro DATASET v1.0 Category: Digital Diary ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Define the maximum number of diary entries
#define MAX_ENTRIES 100

// Define the maximum length of a diary entry
#define MAX_ENTRY_LENGTH 1024

// Define the struct for a diary entry
typedef struct {
    time_t timestamp;
    char entry[MAX_ENTRY_LENGTH];
} DiaryEntry;

// Define the struct for the digital diary
typedef struct {
    DiaryEntry entries[MAX_ENTRIES];
    int num_entries;
} DigitalDiary;

// Create a new digital diary
DigitalDiary* new_digital_diary() {
    DigitalDiary* diary = malloc(sizeof(DigitalDiary));
    diary->num_entries = 0;
    return diary;
}

// Add a new entry to the digital diary
void add_entry(DigitalDiary* diary, char* entry) {
    // Check if the diary is full
    if (diary->num_entries >= MAX_ENTRIES) {
        printf("Error: The diary is full.\n");
        return;
    }

    // Get the current timestamp
    time(&diary->entries[diary->num_entries].timestamp);

    // Copy the entry into the diary
    strcpy(diary->entries[diary->num_entries].entry, entry);

    // Increment the number of entries
    diary->num_entries++;
}

// Print the entries in the digital diary
void print_entries(DigitalDiary* diary) {
    // Check if the diary is empty
    if (diary->num_entries == 0) {
        printf("The diary is empty.\n");
        return;
    }

    // Print each entry
    for (int i = 0; i < diary->num_entries; i++) {
        printf("Entry %d:\n", i + 1);
        printf("Timestamp: %s\n", ctime(&diary->entries[i].timestamp));
        printf("Entry: %s\n", diary->entries[i].entry);
        printf("\n");
    }
}

// Delete a specific entry from the digital diary
void delete_entry(DigitalDiary* diary, int index) {
    // Check if the index is valid
    if (index < 0 || index >= diary->num_entries) {
        printf("Error: The index is invalid.\n");
        return;
    }

    // Shift the entries after the deleted entry to the left
    for (int i = index + 1; i < diary->num_entries; i++) {
        diary->entries[i - 1] = diary->entries[i];
    }

    // Decrement the number of entries
    diary->num_entries--;
}

// Save the digital diary to a file
void save_diary(DigitalDiary* diary, char* filename) {
    // Open the file for writing
    FILE* file = fopen(filename, "w");

    // Check if the file could not be opened
    if (file == NULL) {
        printf("Error: The file could not be opened.\n");
        return;
    }

    // Write the number of entries to the file
    fprintf(file, "%d\n", diary->num_entries);

    // Write each entry to the file
    for (int i = 0; i < diary->num_entries; i++) {
        fprintf(file, "%ld\n", diary->entries[i].timestamp);
        fprintf(file, "%s\n", diary->entries[i].entry);
    }

    // Close the file
    fclose(file);
}

// Load a digital diary from a file
DigitalDiary* load_diary(char* filename) {
    // Open the file for reading
    FILE* file = fopen(filename, "r");

    // Check if the file could not be opened
    if (file == NULL) {
        printf("Error: The file could not be opened.\n");
        return NULL;
    }

    // Create a new digital diary
    DigitalDiary* diary = new_digital_diary();

    // Read the number of entries from the file
    int num_entries;
    fscanf(file, "%d", &num_entries);

    // Read each entry from the file
    for (int i = 0; i < num_entries; i++) {
        time_t timestamp;
        char entry[MAX_ENTRY_LENGTH];
        fscanf(file, "%ld", &timestamp);
        fscanf(file, "%s", entry);

        // Add the entry to the diary
        add_entry(diary, entry);
    }

    // Close the file
    fclose(file);

    // Return the diary
    return diary;
}

// Main function
int main() {
    // Create a new digital diary
    DigitalDiary* diary = new_digital_diary();

    // Add some entries to the diary
    add_entry(diary, "Dear diary,\n\nToday was a great day! I went to the park with my friends and we had a lot of fun.\n\nLove,\nEmily");
    add_entry(diary, "Dear diary,\n\nI'm so happy! I got a promotion at work today!\n\nLove,\nEmily");
    add_entry(diary, "Dear diary,\n\nI'm so sad. My dog died today.\n\nLove,\nEmily");

    // Print the entries in the diary
    print_entries(diary);

    // Delete the second entry from the diary
    delete_entry(diary, 1);

    // Print the entries in the diary again
    print_entries(diary);

    // Save the diary to a file
    save_diary(diary, "my_diary.txt");

    // Load the diary from a file
    DigitalDiary* loaded_diary = load_diary("my_diary.txt");

    // Print the entries in the loaded diary
    print_entries(loaded_diary);

    // Free the memory allocated for the diaries
    free(diary);
    free(loaded_diary);

    return 0;
}