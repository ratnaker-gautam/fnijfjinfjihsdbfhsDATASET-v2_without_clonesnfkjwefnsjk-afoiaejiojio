//GEMINI-pro DATASET v1.0 Category: Fitness Tracker ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_STEPS 100000
#define MAX_HEART_RATE 200

typedef struct {
    int steps;
    int heart_rate;
    time_t timestamp;
} fitness_entry;

void print_fitness_entry(fitness_entry entry) {
    printf("Steps: %d\n", entry.steps);
    printf("Heart rate: %d\n", entry.heart_rate);
    printf("Timestamp: %s\n", ctime(&entry.timestamp));
}

void generate_random_fitness_entries(fitness_entry *entries, int num_entries) {
    for (int i = 0; i < num_entries; i++) {
        entries[i].steps = rand() % MAX_STEPS;
        entries[i].heart_rate = rand() % MAX_HEART_RATE;
        entries[i].timestamp = time(NULL);
    }
}

void sort_fitness_entries_by_timestamp(fitness_entry *entries, int num_entries) {
    for (int i = 0; i < num_entries; i++) {
        for (int j = i + 1; j < num_entries; j++) {
            if (entries[i].timestamp > entries[j].timestamp) {
                fitness_entry temp = entries[i];
                entries[i] = entries[j];
                entries[j] = temp;
            }
        }
    }
}

int main() {
    srand(time(NULL));

    fitness_entry entries[10];
    generate_random_fitness_entries(entries, 10);
    sort_fitness_entries_by_timestamp(entries, 10);

    for (int i = 0; i < 10; i++) {
        print_fitness_entry(entries[i]);
        printf("\n");
    }

    return 0;
}