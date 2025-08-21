//LLAMA2-13B DATASET v1.0 Category: Digital Diary ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define MAX_ENTRIES 100
#define MAX_WORD_LENGTH 50

struct entry {
    int day;
    char mood[MAX_WORD_LENGTH];
    char emotion[MAX_WORD_LENGTH];
    int happiness;
};

struct statistics {
    int total_happiness;
    int avg_happiness;
    int max_happiness;
    int min_happiness;
    int num_entries;
};

void add_entry(struct entry *entries, int day, char *mood, char *emotion) {
    struct entry new_entry = {day, mood, emotion, calculate_happiness(mood, emotion)};
    int i = 0;
    for (i = 0; i < MAX_ENTRIES; i++) {
        if (entries[i].day == new_entry.day) {
            break;
        }
    }
    if (i == MAX_ENTRIES) {
        printf("Error: Maximum number of entries reached\n");
        return;
    }
    strcpy(entries[i].mood, new_entry.mood);
    strcpy(entries[i].emotion, new_entry.emotion);
    entries[i].happiness = new_entry.happiness;
}

int calculate_happiness(char *mood, char *emotion) {
    int happiness = 0;
    if (strstr(mood, "happy") != NULL) {
        happiness += 10;
    } else if (strstr(mood, "sad") != NULL) {
        happiness -= 5;
    } else {
        happiness = 0;
    }
    if (strstr(emotion, "love") != NULL) {
        happiness += 5;
    } else if (strstr(emotion, "hate") != NULL) {
        happiness -= 10;
    }
    return happiness;
}

void print_statistics(struct statistics *stats) {
    printf("Statistics:\n");
    printf("Total happiness: %d\n", stats->total_happiness);
    printf("Average happiness: %f\n", (double)stats->avg_happiness / stats->num_entries);
    printf("Maximum happiness: %d\n", stats->max_happiness);
    printf("Minimum happiness: %d\n", stats->min_happiness);
}

int main() {
    struct entry entries[MAX_ENTRIES];
    struct statistics stats;
    int i = 0;

    // Initialize statistics
    stats.total_happiness = 0;
    stats.avg_happiness = 0;
    stats.max_happiness = 0;
    stats.min_happiness = 0;
    stats.num_entries = 0;

    // Add entries
    for (i = 0; i < 10; i++) {
        char mood[MAX_WORD_LENGTH];
        char emotion[MAX_WORD_LENGTH];
        int day = i + 1;
        printf("Enter mood and emotion for day %d: ", day);
        fgets(mood, MAX_WORD_LENGTH, stdin);
        fgets(emotion, MAX_WORD_LENGTH, stdin);
        add_entry(entries, day, mood, emotion);
    }

    // Calculate statistics
    for (i = 0; i < MAX_ENTRIES; i++) {
        stats.total_happiness += entries[i].happiness;
        stats.avg_happiness += entries[i].happiness;
        if (entries[i].happiness > stats.max_happiness) {
            stats.max_happiness = entries[i].happiness;
        }
        if (entries[i].happiness < stats.min_happiness) {
            stats.min_happiness = entries[i].happiness;
        }
        stats.num_entries++;
    }

    // Print statistics
    print_statistics(&stats);

    return 0;
}