//GEMINI-pro DATASET v1.0 Category: Fitness Tracker ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LEN 20
#define MAX_STAT_LEN 10

typedef struct {
    char name[MAX_NAME_LEN];
    int strength;
    int agility;
    int endurance;
} survivor;

typedef struct {
    char name[MAX_STAT_LEN];
    int value;
} stat;

void print_survivor(survivor *survivor) {
    printf("%s: Strength %d, Agility %d, Endurance %d\n", survivor->name, survivor->strength, survivor->agility, survivor->endurance);
}

void print_stats(stat *stats, int num_stats) {
    for (int i = 0; i < num_stats; i++) {
        printf("%s: %d\n", stats[i].name, stats[i].value);
    }
}

int main() {
    survivor survivors[] = {
        {"John", 10, 8, 12},
        {"Jane", 12, 10, 10},
        {"Mike", 14, 6, 14},
        {"Sarah", 8, 12, 10},
        {"David", 10, 10, 12},
    };

    stat stats[] = {
        {"Strength", 0},
        {"Agility", 0},
        {"Endurance", 0},
    };

    int num_survivors = sizeof(survivors) / sizeof(survivors[0]);
    int num_stats = sizeof(stats) / sizeof(stats[0]);

    // Calculate total stats
    for (int i = 0; i < num_survivors; i++) {
        stats[0].value += survivors[i].strength;
        stats[1].value += survivors[i].agility;
        stats[2].value += survivors[i].endurance;
    }

    // Print survivors
    printf("Survivors:\n");
    for (int i = 0; i < num_survivors; i++) {
        print_survivor(&survivors[i]);
    }

    // Print stats
    printf("\nStats:\n");
    print_stats(stats, num_stats);

    return 0;
}