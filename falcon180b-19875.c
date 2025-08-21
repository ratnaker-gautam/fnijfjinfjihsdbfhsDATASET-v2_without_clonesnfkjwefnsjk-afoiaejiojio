//Falcon-180B DATASET v1.0 Category: Fitness Tracker ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_ENTRIES 100

typedef struct {
    char name[50];
    int age;
    int height;
    int weight;
    int bmi;
    int steps;
} entry_t;

entry_t entries[MAX_ENTRIES];
int num_entries = 0;

void add_entry(char *name, int age, int height, int weight) {
    if (num_entries >= MAX_ENTRIES) {
        printf("Error: Maximum entries reached.\n");
        return;
    }

    entries[num_entries].name[0] = '\0';
    strncpy(entries[num_entries].name, name, sizeof(entries[num_entries].name));
    entries[num_entries].age = age;
    entries[num_entries].height = height;
    entries[num_entries].weight = weight;
    entries[num_entries].bmi = calculate_bmi(entries[num_entries].height, entries[num_entries].weight);
    entries[num_entries].steps = 0;

    num_entries++;
}

int calculate_bmi(int height, int weight) {
    return round((weight / (height * height)) * 10000) / 100;
}

void update_steps(int index, int steps) {
    if (index < 0 || index >= num_entries) {
        printf("Error: Entry not found.\n");
        return;
    }

    entries[index].steps += steps;
}

void display_entries() {
    printf("Name\tAge\tHeight\tWeight\tBMI\tSteps\n");

    for (int i = 0; i < num_entries; i++) {
        printf("%s\t%d\t%d\t%d\t%d\t%d\n", entries[i].name, entries[i].age, entries[i].height, entries[i].weight, entries[i].bmi, entries[i].steps);
    }
}

int main() {
    add_entry("John Doe", 30, 180, 80);
    add_entry("Jane Doe", 25, 165, 60);

    update_steps(0, 10000);

    display_entries();

    return 0;
}