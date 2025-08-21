//GEMINI-pro DATASET v1.0 Category: Digital Diary ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum size of a diary entry
#define MAX_ENTRY_SIZE 1024

// Define the maximum number of diary entries
#define MAX_ENTRIES 10

// Define the structure of a diary entry
typedef struct {
    char date[11];
    char time[9];
    char entry[MAX_ENTRY_SIZE];
} DiaryEntry;

// Define the structure of the digital diary
typedef struct {
    DiaryEntry entries[MAX_ENTRIES];
    int num_entries;
} DigitalDiary;

// Create a new digital diary
DigitalDiary *create_diary() {
    DigitalDiary *diary = malloc(sizeof(DigitalDiary));
    diary->num_entries = 0;
    return diary;
}

// Add a new entry to the digital diary
void add_entry(DigitalDiary *diary, char *date, char *time, char *entry) {
    if (diary->num_entries < MAX_ENTRIES) {
        strcpy(diary->entries[diary->num_entries].date, date);
        strcpy(diary->entries[diary->num_entries].time, time);
        strcpy(diary->entries[diary->num_entries].entry, entry);
        diary->num_entries++;
    } else {
        printf("Error: The diary is full.\n");
    }
}

// Print the entries in the digital diary
void print_entries(DigitalDiary *diary) {
    for (int i = 0; i < diary->num_entries; i++) {
        printf("%s %s\n", diary->entries[i].date, diary->entries[i].time);
        printf("%s\n\n", diary->entries[i].entry);
    }
}

// Delete an entry from the digital diary
void delete_entry(DigitalDiary *diary, int index) {
    if (index >= 0 && index < diary->num_entries) {
        for (int i = index; i < diary->num_entries - 1; i++) {
            diary->entries[i] = diary->entries[i + 1];
        }
        diary->num_entries--;
    } else {
        printf("Error: Invalid index.\n");
    }
}

// Save the digital diary to a file
void save_diary(DigitalDiary *diary, char *filename) {
    FILE *fp = fopen(filename, "w");
    if (fp != NULL) {
        for (int i = 0; i < diary->num_entries; i++) {
            fprintf(fp, "%s %s\n", diary->entries[i].date, diary->entries[i].time);
            fprintf(fp, "%s\n\n", diary->entries[i].entry);
        }
        fclose(fp);
    } else {
        printf("Error: Could not open file for writing.\n");
    }
}

// Load the digital diary from a file
void load_diary(DigitalDiary *diary, char *filename) {
    FILE *fp = fopen(filename, "r");
    if (fp != NULL) {
        while (!feof(fp)) {
            char date[11];
            char time[9];
            char entry[MAX_ENTRY_SIZE];
            fscanf(fp, "%s %s\n", date, time);
            fgets(entry, MAX_ENTRY_SIZE, fp);
            add_entry(diary, date, time, entry);
        }
        fclose(fp);
    } else {
        printf("Error: Could not open file for reading.\n");
    }
}

// Main function
int main() {
    // Create a new digital diary
    DigitalDiary *diary = create_diary();

    // Add some entries to the diary
    add_entry(diary, "2023-03-08", "10:00", "Dear diary, I had a great day today. I went for a walk in the park and saw some beautiful flowers.");
    add_entry(diary, "2023-03-09", "12:00", "Dear diary, I had a difficult day today. I had to deal with a lot of stress at work.");
    add_entry(diary, "2023-03-10", "14:00", "Dear diary, I had a wonderful day today. I spent time with my family and friends.");

    // Print the entries in the diary
    print_entries(diary);

    // Delete an entry from the diary
    delete_entry(diary, 1);

    // Save the diary to a file
    save_diary(diary, "diary.txt");

    // Load the diary from a file
    load_diary(diary, "diary.txt");

    // Print the entries in the diary again
    print_entries(diary);

    // Free the memory allocated for the diary
    free(diary);

    return 0;
}