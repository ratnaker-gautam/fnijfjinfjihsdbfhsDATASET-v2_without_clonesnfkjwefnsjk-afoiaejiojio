//GEMINI-pro DATASET v1.0 Category: Digital Diary ; Style: retro
// Retro Digital Diary in C

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Entry structure
typedef struct {
    char date[11];  // "yyyy-mm-dd"
    char time[9];   // "hh:mm:ss"
    char text[1024];
} Entry;

// Diary structure
typedef struct {
    Entry entries[100];
    int num_entries;
} Diary;

// Function to add an entry to the diary
void add_entry(Diary *diary) {
    // Get the current date and time
    time_t now = time(NULL);
    struct tm *tm = localtime(&now);
    strftime(diary->entries[diary->num_entries].date, sizeof(diary->entries[diary->num_entries].date), "%Y-%m-%d", tm);
    strftime(diary->entries[diary->num_entries].time, sizeof(diary->entries[diary->num_entries].time), "%H:%M:%S", tm);

    // Get the entry text from the user
    printf("Enter your entry: ");
    fgets(diary->entries[diary->num_entries].text, sizeof(diary->entries[diary->num_entries].text), stdin);

    // Increment the number of entries
    diary->num_entries++;
}

// Function to print the diary
void print_diary(Diary *diary) {
    for (int i = 0; i < diary->num_entries; i++) {
        printf("%s %s\n", diary->entries[i].date, diary->entries[i].time);
        printf("%s\n\n", diary->entries[i].text);
    }
}

// Main function
int main() {
    // Create a new diary
    Diary diary;
    diary.num_entries = 0;

    // Add some entries to the diary
    add_entry(&diary);
    add_entry(&diary);
    add_entry(&diary);

    // Print the diary
    print_diary(&diary);

    return 0;
}