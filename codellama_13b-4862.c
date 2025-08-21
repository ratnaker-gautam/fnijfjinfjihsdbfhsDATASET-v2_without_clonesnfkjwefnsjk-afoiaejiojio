//Code Llama-13B DATASET v1.0 Category: Digital Diary ; Style: grateful
/*
 * Digital Diary
 * Written by [Your Name]
 *
 * A program to help users keep track of their day-to-day activities,
 * emotions, and experiences in a grateful style.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ENTRIES 100
#define MAX_LENGTH 256

typedef struct {
    char date[11];
    char time[9];
    char activity[MAX_LENGTH];
    char emotion[MAX_LENGTH];
    char experience[MAX_LENGTH];
} DiaryEntry;

void add_entry(DiaryEntry* entries, int* num_entries) {
    // Prompt the user for information
    printf("Enter the date (MM/DD/YYYY): ");
    fgets(entries[*num_entries].date, sizeof(entries[*num_entries].date), stdin);
    printf("Enter the time (HH:MM:SS): ");
    fgets(entries[*num_entries].time, sizeof(entries[*num_entries].time), stdin);
    printf("Enter the activity: ");
    fgets(entries[*num_entries].activity, sizeof(entries[*num_entries].activity), stdin);
    printf("Enter the emotion: ");
    fgets(entries[*num_entries].emotion, sizeof(entries[*num_entries].emotion), stdin);
    printf("Enter the experience: ");
    fgets(entries[*num_entries].experience, sizeof(entries[*num_entries].experience), stdin);

    // Increment the number of entries
    (*num_entries)++;
}

void print_entries(DiaryEntry* entries, int num_entries) {
    // Print the entries in reverse order
    for (int i = num_entries - 1; i >= 0; i--) {
        printf("%s %s\n", entries[i].date, entries[i].time);
        printf("Activity: %s\n", entries[i].activity);
        printf("Emotion: %s\n", entries[i].emotion);
        printf("Experience: %s\n\n", entries[i].experience);
    }
}

int main() {
    DiaryEntry entries[MAX_ENTRIES];
    int num_entries = 0;

    // Add entries to the diary
    add_entry(entries, &num_entries);
    add_entry(entries, &num_entries);
    add_entry(entries, &num_entries);

    // Print the entries
    print_entries(entries, num_entries);

    return 0;
}