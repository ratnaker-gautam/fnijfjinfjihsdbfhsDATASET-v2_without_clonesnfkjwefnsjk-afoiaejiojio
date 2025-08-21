//Falcon-180B DATASET v1.0 Category: Digital Diary ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_ENTRIES 1000
#define MAX_ENTRY_LENGTH 5000

typedef struct {
    char date[20];
    char time[10];
    char entry[MAX_ENTRY_LENGTH];
} Entry;

void add_entry(Entry entries[], int num_entries, char* date, char* time, char* entry) {
    if (num_entries >= MAX_ENTRIES) {
        printf("Error: Maximum number of entries reached.\n");
        return;
    }

    strcpy(entries[num_entries].date, date);
    strcpy(entries[num_entries].time, time);
    strcpy(entries[num_entries].entry, entry);

    num_entries++;
}

void display_entries(Entry entries[], int num_entries) {
    printf("Date\tTime\tEntry\n");
    for (int i = 0; i < num_entries; i++) {
        printf("%s\t%s\t%s\n", entries[i].date, entries[i].time, entries[i].entry);
    }
}

void sort_entries(Entry entries[], int num_entries) {
    for (int i = 0; i < num_entries - 1; i++) {
        for (int j = i + 1; j < num_entries; j++) {
            if (strcmp(entries[i].date, entries[j].date) > 0) {
                Entry temp = entries[i];
                entries[i] = entries[j];
                entries[j] = temp;
            }
        }
    }
}

int main() {
    Entry entries[MAX_ENTRIES];
    int num_entries = 0;

    time_t now = time(NULL);
    struct tm* current_time = localtime(&now);

    char date[20];
    strftime(date, 20, "%Y-%m-%d", current_time);

    while (1) {
        printf("Enter an entry:\n");
        fgets(entries[num_entries].entry, MAX_ENTRY_LENGTH, stdin);

        char time_buffer[10];
        strftime(time_buffer, 10, "%H:%M:%S", current_time);

        strcpy(entries[num_entries].date, date);
        strcpy(entries[num_entries].time, time_buffer);

        num_entries++;

        if (num_entries >= MAX_ENTRIES) {
            printf("Maximum number of entries reached. Exiting...\n");
            break;
        }
    }

    sort_entries(entries, num_entries);
    display_entries(entries, num_entries);

    return 0;
}