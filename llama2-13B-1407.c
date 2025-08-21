//LLAMA2-13B DATASET v1.0 Category: Digital Diary ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define DAYS_IN_MONTH 30
#define MAX_ENTRIES 30

typedef struct {
    char day[5];
    char activity[50];
    char emotion[50];
    int count;
} entry_t;

entry_t entries[MAX_ENTRIES];
int num_entries = 0;

void add_entry(char day[5], char activity[50], char emotion[50]);
void display_entries();
void calculate_stats();

int main() {
    char day[5];
    char activity[50];
    char emotion[50];

    while (1) {
        printf("Enter date (DD/MM): ");
        fgets(day, 5, stdin);
        printf("Enter activity: ");
        fgets(activity, 50, stdin);
        printf("Enter emotion: ");
        fgets(emotion, 50, stdin);

        add_entry(day, activity, emotion);

        if (num_entries == MAX_ENTRIES) {
            printf("Maximum number of entries reached. Please delete some entries before adding more.\n");
        }
    }

    return 0;
}

void add_entry(char day[5], char activity[50], char emotion[50]) {
    int i;

    for (i = 0; i < num_entries; i++) {
        if (strcmp(entries[i].day, day) == 0) {
            // Entry already exists, increment count
            entries[i].count++;
            break;
        }
    }

    if (i == num_entries) {
        // New entry, add to end of array
        strcpy(entries[num_entries].day, day);
        strcpy(entries[num_entries].activity, activity);
        strcpy(entries[num_entries].emotion, emotion);
        entries[num_entries].count = 1;
        num_entries++;
    }
}

void display_entries() {
    int i;

    for (i = 0; i < num_entries; i++) {
        printf("%2d/%s: %s (%d times)\n",
            entries[i].day[0] - '0',
            entries[i].day,
            entries[i].activity,
            entries[i].count);
    }
}

void calculate_stats() {
    int i, j;
    int total_happy = 0, total_sad = 0, total_neutral = 0;

    for (i = 0; i < num_entries; i++) {
        if (strcmp(entries[i].emotion, "happy") == 0) {
            total_happy++;
        } else if (strcmp(entries[i].emotion, "sad") == 0) {
            total_sad++;
        } else {
            total_neutral++;
        }
    }

    printf("Statistics for %d entries:\n", num_entries);
    printf("Total happy: %d (%.2f%% of total entries)\n", total_happy,
        (total_happy * 100) / num_entries);
    printf("Total sad: %d (%.2f%% of total entries)\n", total_sad,
        (total_sad * 100) / num_entries);
    printf("Total neutral: %d (%.2f%% of total entries)\n", total_neutral,
        (total_neutral * 100) / num_entries);
}