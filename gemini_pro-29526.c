//GEMINI-pro DATASET v1.0 Category: Digital Diary ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ENTRIES 100

typedef struct {
    char date[11];
    char time[9];
    char entry[1000];
} DiaryEntry;

DiaryEntry entries[MAX_ENTRIES];
int num_entries = 0;

void add_entry(char *date, char *time, char *entry) {
    if (num_entries >= MAX_ENTRIES) {
        printf("Error: diary is full!\n");
        return;
    }

    strcpy(entries[num_entries].date, date);
    strcpy(entries[num_entries].time, time);
    strcpy(entries[num_entries].entry, entry);
    num_entries++;
}

void print_entry(int index) {
    if (index < 0 || index >= num_entries) {
        printf("Error: invalid entry index!\n");
        return;
    }

    printf("Date: %s\n", entries[index].date);
    printf("Time: %s\n", entries[index].time);
    printf("Entry: %s\n", entries[index].entry);
}

void print_all_entries() {
    for (int i = 0; i < num_entries; i++) {
        print_entry(i);
        printf("\n");
    }
}

int main() {
    add_entry("2023-01-01", "09:00:00", "Woke up feeling refreshed and ready to start the new year!");
    add_entry("2023-01-02", "12:00:00", "Had a great lunch with friends at a new restaurant.");
    add_entry("2023-01-03", "17:00:00", "Finished reading a really good book.");
    add_entry("2023-01-04", "21:00:00", "Went to the movies with my family.");
    add_entry("2023-01-05", "08:00:00", "Woke up feeling tired but still motivated to get things done.");

    print_all_entries();

    return 0;
}