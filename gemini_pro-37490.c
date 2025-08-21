//GEMINI-pro DATASET v1.0 Category: Digital Diary ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of entries in the diary
#define MAX_ENTRIES 100

// Define the maximum length of each entry
#define MAX_ENTRY_LENGTH 1024

// Define the structure of a diary entry
typedef struct {
    char entry_date[11];
    char entry_time[9];
    char entry_text[MAX_ENTRY_LENGTH];
} diary_entry;

// Define the structure of the digital diary
typedef struct {
    diary_entry entries[MAX_ENTRIES];
    int num_entries;
} digital_diary;

// Create a new digital diary
digital_diary* create_digital_diary() {
    digital_diary* diary = malloc(sizeof(digital_diary));
    diary->num_entries = 0;
    return diary;
}

// Add a new entry to the digital diary
void add_entry(digital_diary* diary, char* date, char* time, char* text) {
    if (diary->num_entries >= MAX_ENTRIES) {
        printf("Error: The diary is full.\n");
        return;
    }

    strcpy(diary->entries[diary->num_entries].entry_date, date);
    strcpy(diary->entries[diary->num_entries].entry_time, time);
    strcpy(diary->entries[diary->num_entries].entry_text, text);
    diary->num_entries++;
}

// Print all entries of the digital diary
void print_entries(digital_diary* diary) {
    for (int i = 0; i < diary->num_entries; i++) {
        printf("Entry %d:\n", i + 1);
        printf("Date: %s\n", diary->entries[i].entry_date);
        printf("Time: %s\n", diary->entries[i].entry_time);
        printf("Text: %s\n", diary->entries[i].entry_text);
        printf("\n");
    }
}

// Search for an entry by date
void search_entry_by_date(digital_diary* diary, char* date) {
    int found = 0;
    for (int i = 0; i < diary->num_entries; i++) {
        if (strcmp(diary->entries[i].entry_date, date) == 0) {
            printf("Entry found:\n");
            printf("Date: %s\n", diary->entries[i].entry_date);
            printf("Time: %s\n", diary->entries[i].entry_time);
            printf("Text: %s\n", diary->entries[i].entry_text);
            printf("\n");
            found = 1;
        }
    }
    if (!found) {
        printf("No entry found for the specified date.\n");
    }
}

// Search for an entry by keyword
void search_entry_by_keyword(digital_diary* diary, char* keyword) {
    int found = 0;
    for (int i = 0; i < diary->num_entries; i++) {
        if (strstr(diary->entries[i].entry_text, keyword) != NULL) {
            printf("Entry found:\n");
            printf("Date: %s\n", diary->entries[i].entry_date);
            printf("Time: %s\n", diary->entries[i].entry_time);
            printf("Text: %s\n", diary->entries[i].entry_text);
            printf("\n");
            found = 1;
        }
    }
    if (!found) {
        printf("No entry found for the specified keyword.\n");
    }
}

// Delete an entry by index
void delete_entry(digital_diary* diary, int index) {
    if (index < 0 || index >= diary->num_entries) {
        printf("Error: Invalid index.\n");
        return;
    }

    for (int i = index; i < diary->num_entries - 1; i++) {
        diary->entries[i] = diary->entries[i + 1];
    }

    diary->num_entries--;
}

// Save the digital diary to a file
void save_diary(digital_diary* diary, char* filename) {
    FILE* file = fopen(filename, "w");
    if (file == NULL) {
        printf("Error: Could not open the file.\n");
        return;
    }

    for (int i = 0; i < diary->num_entries; i++) {
        fprintf(file, "%s %s %s\n", diary->entries[i].entry_date, diary->entries[i].entry_time, diary->entries[i].entry_text);
    }

    fclose(file);
}

// Load the digital diary from a file
digital_diary* load_diary(char* filename) {
    FILE* file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error: Could not open the file.\n");
        return NULL;
    }

    digital_diary* diary = create_digital_diary();

    char line[2048];
    while (fgets(line, sizeof(line), file)) {
        char* date = strtok(line, " ");
        char* time = strtok(NULL, " ");
        char* text = strtok(NULL, "\n");

        add_entry(diary, date, time, text);
    }

    fclose(file);

    return diary;
}

// Main function
int main() {
    // Create a new digital diary
    digital_diary* diary = create_digital_diary();

    // Add some entries to the diary
    add_entry(diary, "2023-01-01", "10:00 AM", "Today I woke up feeling refreshed and ready to take on the day.");
    add_entry(diary, "2023-01-02", "11:00 AM", "I had a great meeting with my team and we made a lot of progress on our project.");
    add_entry(diary, "2023-01-03", "12:00 PM", "I went for a walk in the park and enjoyed the fresh air and sunshine.");

    // Print all entries of the diary
    print_entries(diary);

    // Search for an entry by date
    search_entry_by_date(diary, "2023-01-02");

    // Search for an entry by keyword
    search_entry_by_keyword(diary, "meeting");

    // Delete an entry by index
    delete_entry(diary, 1);

    // Save the digital diary to a file
    save_diary(diary, "diary.txt");

    // Load the digital diary from a file
    digital_diary* loaded_diary = load_diary("diary.txt");

    // Print all entries of the loaded diary
    print_entries(loaded_diary);

    // Free the memory allocated for the digital diary
    free(diary);
    free(loaded_diary);

    return 0;
}