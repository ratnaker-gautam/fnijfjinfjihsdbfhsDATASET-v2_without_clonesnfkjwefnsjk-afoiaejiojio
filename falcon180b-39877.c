//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_ENTRIES 100
#define MAX_ENTRY_LENGTH 500

typedef struct {
    char date[20];
    char time[20];
    char entry[MAX_ENTRY_LENGTH];
} entry_t;

entry_t entries[MAX_ENTRIES];
int num_entries = 0;

void add_entry(char* date, char* time, char* entry) {
    if (num_entries >= MAX_ENTRIES) {
        printf("Error: maximum number of entries reached.\n");
        return;
    }
    strncpy(entries[num_entries].date, date, 20);
    strncpy(entries[num_entries].time, time, 20);
    strncpy(entries[num_entries].entry, entry, MAX_ENTRY_LENGTH);
    num_entries++;
}

void display_entries() {
    printf("Entries:\n");
    for (int i = 0; i < num_entries; i++) {
        printf("Date: %s\nTime: %s\nEntry: %s\n\n", entries[i].date, entries[i].time, entries[i].entry);
    }
}

void delete_entry(int index) {
    if (index >= num_entries || index < 0) {
        printf("Error: invalid entry index.\n");
        return;
    }
    num_entries--;
    for (int i = index; i < num_entries; i++) {
        strncpy(entries[i].date, entries[i+1].date, 20);
        strncpy(entries[i].time, entries[i+1].time, 20);
        strncpy(entries[i].entry, entries[i+1].entry, MAX_ENTRY_LENGTH);
    }
}

void search_entries(char* keyword) {
    for (int i = 0; i < num_entries; i++) {
        if (strstr(entries[i].entry, keyword)!= NULL) {
            printf("Entry found:\n");
            printf("Date: %s\nTime: %s\nEntry: %s\n\n", entries[i].date, entries[i].time, entries[i].entry);
        }
    }
}

int main() {
    srand(time(NULL));
    char* dates[] = {"January", "February", "March", "April", "May", "June", "July", "August", "September", "October", "November", "December"};
    char* date = dates[rand() % 12];
    char* time = "00:00:00";
    char* entry = "This is my first entry.";
    add_entry(date, time, entry);
    char* keyword = "first";
    search_entries(keyword);
    display_entries();
    delete_entry(0);
    display_entries();
    return 0;
}