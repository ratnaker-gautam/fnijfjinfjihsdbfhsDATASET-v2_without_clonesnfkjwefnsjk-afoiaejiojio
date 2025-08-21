//Falcon-180B DATASET v1.0 Category: Fitness Tracker ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_ENTRIES 1000
#define MAX_ENTRY_LENGTH 100

typedef struct {
    char name[MAX_ENTRY_LENGTH];
    int duration;
    float distance;
    float speed;
    float calories;
    float steps;
    float heart_rate;
    time_t timestamp;
} Entry;

Entry entries[MAX_ENTRIES];
int num_entries = 0;

void add_entry(const char* name, int duration, float distance, float speed, float calories, float steps, float heart_rate) {
    if (num_entries >= MAX_ENTRIES) {
        printf("Error: Cannot add more entries.\n");
        return;
    }

    Entry entry = {
       .name = name,
       .duration = duration,
       .distance = distance,
       .speed = speed,
       .calories = calories,
       .steps = steps,
       .heart_rate = heart_rate,
       .timestamp = time(NULL)
    };

    num_entries++;
    entries[num_entries - 1] = entry;
}

void print_entries() {
    printf("Name\tDuration\tDistance\tSpeed\tCalories\tSteps\tHeart Rate\tTimestamp\n");
    for (int i = 0; i < num_entries; i++) {
        Entry entry = entries[i];
        printf("%-20s\t%d\t%.2f\t%.2f\t%.2f\t%d\t%.2f\t%s\n", entry.name, entry.duration, entry.distance, entry.speed, entry.calories, entry.steps, entry.heart_rate, ctime(&entry.timestamp));
    }
}

int main() {
    add_entry("Running", 30, 3.0, 6.0, 200.0, 1000, 150.0);
    add_entry("Swimming", 45, 2.5, 4.0, 250.0, 2000, 120.0);
    add_entry("Cycling", 60, 10.0, 15.0, 350.0, 3000, 160.0);

    print_entries();

    return 0;
}