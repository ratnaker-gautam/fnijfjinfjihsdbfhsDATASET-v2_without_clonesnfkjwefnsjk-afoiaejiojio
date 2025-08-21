//Falcon-180B DATASET v1.0 Category: Fitness Tracker ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <math.h>

#define MAX_ENTRIES 100

struct entry {
    char *exercise;
    int duration;
    float calories;
};

struct entry entries[MAX_ENTRIES];
int num_entries = 0;

void add_entry(char *exercise, int duration) {
    if (num_entries >= MAX_ENTRIES) {
        printf("Error: Maximum number of entries reached.\n");
        return;
    }
    struct entry new_entry = {.exercise = exercise,.duration = duration};
    entries[num_entries++] = new_entry;
}

void calculate_calories(struct entry *entry) {
    float MET;
    if (strcmp(entry->exercise, "Running") == 0) {
        MET = 7.0;
    } else if (strcmp(entry->exercise, "Cycling") == 0) {
        MET = 8.0;
    } else if (strcmp(entry->exercise, "Swimming") == 0) {
        MET = 10.0;
    } else {
        MET = 6.0;
    }
    entry->calories = (MET * entry->duration) / 60.0;
}

void print_entries() {
    printf("Exercise\tDuration\tCalories\n");
    for (int i = 0; i < num_entries; i++) {
        printf("%s\t\t%d minutes\t\t%.2f kcal\n", entries[i].exercise, entries[i].duration, entries[i].calories);
    }
}

int main() {
    srand(time(NULL));
    add_entry("Running", rand() % 60 + 1);
    add_entry("Cycling", rand() % 60 + 1);
    add_entry("Swimming", rand() % 60 + 1);
    calculate_calories(entries);
    print_entries();
    return 0;
}