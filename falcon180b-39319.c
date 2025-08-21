//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_ENTRIES 1000
#define MAX_ENTRY_SIZE 1000

typedef struct {
    char date[20];
    char time[20];
    char entry[MAX_ENTRY_SIZE];
} entry_t;

entry_t diary[MAX_ENTRIES];
int num_entries = 0;

void add_entry(char* date, char* time, char* entry) {
    if (num_entries >= MAX_ENTRIES) {
        printf("Diary full, cannot add more entries.\n");
        return;
    }

    strcpy(diary[num_entries].date, date);
    strcpy(diary[num_entries].time, time);
    strcpy(diary[num_entries].entry, entry);

    num_entries++;
}

void print_entry(int index) {
    if (index >= num_entries || index < 0) {
        printf("Invalid entry index.\n");
        return;
    }

    printf("Date: %s\n", diary[index].date);
    printf("Time: %s\n", diary[index].time);
    printf("Entry:\n%s\n", diary[index].entry);
}

void print_diary() {
    for (int i = 0; i < num_entries; i++) {
        print_entry(i);
    }
}

int main() {
    srand(time(NULL));

    add_entry("Jan 1, 2022", "12:00 AM", "Happy New Year!");
    add_entry("Jan 2, 2022", "10:30 PM", "Had a great day today!");
    add_entry("Jan 3, 2022", "8:45 AM", "Woke up feeling refreshed.");

    print_diary();

    return 0;
}