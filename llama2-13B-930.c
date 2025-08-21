//LLAMA2-13B DATASET v1.0 Category: Digital Diary ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ENTRIES 100
#define MAX_WORD_LENGTH 50

struct entry {
    char date[20];
    char entry[MAX_WORD_LENGTH];
    int happiness;
};

int main() {
    struct entry entries[MAX_ENTRIES];
    int i, j, k;
    char word[MAX_WORD_LENGTH];
    int happiness;

    // Initialize the array with default values
    for (i = 0; i < MAX_ENTRIES; i++) {
        strcpy(entries[i].date, "");
        strcpy(entries[i].entry, "");
        entries[i].happiness = 0;
    }

    // Read and store the user's input
    while (1) {
        printf("Enter a date (mm/dd/yyyy): ");
        fgets(entries[i].date, 20, stdin);
        printf("Enter an entry (max %d characters): ", MAX_WORD_LENGTH);
        fgets(entries[i].entry, MAX_WORD_LENGTH, stdin);
        happiness = get_happiness(entries[i].entry);
        entries[i].happiness = happiness;
        i++;

        // Check if the user wants to exit
        if (i == MAX_ENTRIES) {
            break;
        }
    }

    // Print the statistical analysis
    for (i = 0; i < MAX_ENTRIES; i++) {
        printf("Date: %s\n", entries[i].date);
        printf("Entry: %s\n", entries[i].entry);
        printf("Happiness: %d\n", entries[i].happiness);
    }

    // Calculate the average happiness
    float avg_happiness = 0;
    for (i = 0; i < MAX_ENTRIES; i++) {
        avg_happiness += entries[i].happiness;
    }
    avg_happiness /= MAX_ENTRIES;
    printf("Average Happiness: %f\n", avg_happiness);

    // Calculate the standard deviation of happiness
    float std_dev = 0;
    for (i = 0; i < MAX_ENTRIES; i++) {
        std_dev += (entries[i].happiness - avg_happiness) * (entries[i].happiness - avg_happiness);
    }
    std_dev /= MAX_ENTRIES;
    std_dev = sqrt(std_dev);
    printf("Standard Deviation of Happiness: %f\n", std_dev);

    return 0;
}

// Get the happiness rating from the user's input
int get_happiness(char *entry) {
    int happiness = 0;

    // Check if the entry is a positive word
    for (int i = 0; i < strlen(entry); i++) {
        if (isalpha(entry[i])) {
            happiness++;
        }
    }

    // Calculate the happiness rating
    happiness /= strlen(entry);

    return happiness;
}