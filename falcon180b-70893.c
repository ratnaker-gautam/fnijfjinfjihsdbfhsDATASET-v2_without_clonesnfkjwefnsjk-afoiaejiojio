//Falcon-180B DATASET v1.0 Category: Fitness Tracker ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_ENTRIES 100
#define MAX_ENTRY_LENGTH 100

typedef struct {
    char activity[MAX_ENTRY_LENGTH];
    time_t timestamp;
} Entry;

Entry entries[MAX_ENTRIES];
int num_entries = 0;

void add_entry(char* activity) {
    if (num_entries >= MAX_ENTRIES) {
        printf("Sorry, the activity log is full.\n");
        return;
    }

    strncpy(entries[num_entries].activity, activity, MAX_ENTRY_LENGTH);
    entries[num_entries].timestamp = time(NULL);
    num_entries++;
}

void view_entries() {
    if (num_entries == 0) {
        printf("No activity logged yet.\n");
        return;
    }

    printf("Activity log:\n");
    for (int i = 0; i < num_entries; i++) {
        char timestamp_str[MAX_ENTRY_LENGTH];
        strftime(timestamp_str, MAX_ENTRY_LENGTH, "%Y-%m-%d %H:%M:%S", localtime(&entries[i].timestamp));

        printf("%s - %s\n", timestamp_str, entries[i].activity);
    }
}

int main() {
    srand(time(NULL));

    char* activities[] = {"Running", "Swimming", "Cycling", "Yoga", "Dancing", "Hiking", "Weightlifting", "Boxing", "Pilates", "Rowing"};

    for (int i = 0; i < 10; i++) {
        add_entry(activities[rand() % 10]);
    }

    view_entries();

    return 0;
}