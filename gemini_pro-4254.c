//GEMINI-pro DATASET v1.0 Category: Digital Diary ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum length of a diary entry
#define MAX_ENTRY_LENGTH 1024

// Define the maximum number of diary entries
#define MAX_ENTRIES 10

// Define the structure of a diary entry
typedef struct diary_entry {
    char date[11];
    char time[9];
    char entry[MAX_ENTRY_LENGTH];
} diary_entry;

// Define the structure of the digital diary
typedef struct digital_diary {
    diary_entry entries[MAX_ENTRIES];
    int num_entries;
} digital_diary;

// Create a new digital diary
digital_diary* create_diary() {
    digital_diary* diary = malloc(sizeof(digital_diary));
    diary->num_entries = 0;
    return diary;
}

// Add a new entry to the digital diary
void add_entry(digital_diary* diary, char* date, char* time, char* entry) {
    if (diary->num_entries < MAX_ENTRIES) {
        strcpy(diary->entries[diary->num_entries].date, date);
        strcpy(diary->entries[diary->num_entries].time, time);
        strcpy(diary->entries[diary->num_entries].entry, entry);
        diary->num_entries++;
    } else {
        printf("Error: Maximum number of diary entries reached.\n");
    }
}

// Print a specific entry from the digital diary
void print_entry(digital_diary* diary, int index) {
    if (index >= 0 && index < diary->num_entries) {
        printf("Date: %s\n", diary->entries[index].date);
        printf("Time: %s\n", diary->entries[index].time);
        printf("Entry: %s\n", diary->entries[index].entry);
    } else {
        printf("Error: Invalid entry index.\n");
    }
}

// Print all entries from the digital diary
void print_all_entries(digital_diary* diary) {
    for (int i = 0; i < diary->num_entries; i++) {
        print_entry(diary, i);
        printf("\n");
    }
}

// Delete a specific entry from the digital diary
void delete_entry(digital_diary* diary, int index) {
    if (index >= 0 && index < diary->num_entries) {
        for (int i = index; i < diary->num_entries - 1; i++) {
            diary->entries[i] = diary->entries[i + 1];
        }
        diary->num_entries--;
    } else {
        printf("Error: Invalid entry index.\n");
    }
}

// Save the digital diary to a file
void save_diary(digital_diary* diary, char* filename) {
    FILE* f = fopen(filename, "w");
    if (f == NULL) {
        printf("Error: Could not open file %s.\n", filename);
        return;
    }

    for (int i = 0; i < diary->num_entries; i++) {
        fprintf(f, "%s,%s,%s\n", diary->entries[i].date, diary->entries[i].time, diary->entries[i].entry);
    }

    fclose(f);
}

// Load the digital diary from a file
digital_diary* load_diary(char* filename) {
    digital_diary* diary = create_diary();

    FILE* f = fopen(filename, "r");
    if (f == NULL) {
        printf("Error: Could not open file %s.\n", filename);
        return diary;
    }

    char line[1024];
    while (fgets(line, sizeof(line), f)) {
        char* date = strtok(line, ",");
        char* time = strtok(NULL, ",");
        char* entry = strtok(NULL, ",");

        // Remove the newline character from the entry
        entry[strlen(entry) - 1] = '\0';

        add_entry(diary, date, time, entry);
    }

    fclose(f);

    return diary;
}

// Main function
int main() {
    // Create a new digital diary
    digital_diary* diary = create_diary();

    // Add some entries to the diary
    add_entry(diary, "2023-02-28", "10:00", "Today was a great day. I went for a walk in the park and saw some beautiful flowers.");
    add_entry(diary, "2023-02-28", "15:00", "I had a meeting with my boss today. It went well and I got a raise.");
    add_entry(diary, "2023-03-01", "09:00", "I started working on a new project today. It's challenging but I'm excited to learn new things.");

    // Print all entries from the diary
    print_all_entries(diary);

    // Save the diary to a file
    save_diary(diary, "diary.txt");

    // Load the diary from a file
    digital_diary* loaded_diary = load_diary("diary.txt");

    // Print all entries from the loaded diary
    print_all_entries(loaded_diary);

    // Delete an entry from the diary
    delete_entry(diary, 1);

    // Print all entries from the diary again
    print_all_entries(diary);

    return 0;
}