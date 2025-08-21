//LLAMA2-13B DATASET v1.0 Category: Digital Diary ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Structure to store daily entries
typedef struct {
    int day;
    char *entry;
} daily_entry;

// Array to store daily entries
daily_entry entries[365];

// Function to add a new daily entry
void add_entry(char *entry) {
    int i;
    for (i = 0; i < 365; i++) {
        if (strcmp(entries[i].entry, NULL) == 0) {
            break;
        }
    }
    if (i == 365) {
        printf("Error: Daily entry array is full\n");
        return;
    }
    entries[i].entry = entry;
    entries[i].day = getdate();
}

// Function to display the daily entries
void display_entries() {
    int i;
    for (i = 0; i < 365; i++) {
        if (entries[i].entry != NULL) {
            printf("%d: %s\n", entries[i].day, entries[i].entry);
        }
    }
}

// Function to calculate the daily average temperature
double calculate_avg_temp(int day) {
    double sum = 0;
    int i;
    for (i = 0; i < 365; i++) {
        if (entries[i].day == day) {
            sum += atof(entries[i].entry);
        }
    }
    return sum / (i == 365 ? 1 : 365);
}

int main() {
    char line[100];
    int day;

    // Initialize the daily entry array
    for (int i = 0; i < 365; i++) {
        entries[i].entry = NULL;
    }

    // Prompt the user to enter daily entries
    while (1) {
        printf("Enter today's temperature (C): ");
        fgets(line, 100, stdin);
        day = getdate();
        add_entry(line);
        display_entries();
    }

    // Calculate and display the daily average temperature
    while (1) {
        printf("What day would you like to know the average temperature for? ");
        scanf("%d", &day);
        double avg_temp = calculate_avg_temp(day);
        printf("The average temperature for %d is %f\n", day, avg_temp);
    }

    return 0;
}