//GPT-4o-mini DATASET v1.0 Category: Automated Fortune Teller ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_FORTUNES 10
#define MAX_LENGTH 256

// Structure to hold each fortune
typedef struct {
    char fortune[MAX_LENGTH];
} Fortune;

// Function prototypes
void loadFortunes(Fortune fortunes[], int *count);
void displayFortune(Fortune fortunes[], int count);

int main() {
    Fortune fortunes[MAX_FORTUNES];
    int count = 0;

    // Load fortunes from file
    loadFortunes(fortunes, &count);

    // Seed the random number generator
    srand((unsigned int)time(NULL));

    // Display a random fortune
    displayFortune(fortunes, count);

    return 0;
}

// Function to load fortunes from a file
void loadFortunes(Fortune fortunes[], int *count) {
    FILE *file = fopen("fortunes.txt", "r");
    if (file == NULL) {
        fprintf(stderr, "Error: Could not open fortunes.txt\n");
        exit(EXIT_FAILURE);
    }

    while (fgets(fortunes[*count].fortune, MAX_LENGTH, file) != NULL) {
        // Remove newline character if present
        fortunes[*count].fortune[strcspn(fortunes[*count].fortune, "\n")] = 0; 
        (*count)++;
        if (*count >= MAX_FORTUNES) {
            break; // Prevent exceeding the maximum
        }
    }

    fclose(file);
}

// Function to display a random fortune
void displayFortune(Fortune fortunes[], int count) {
    if (count == 0) {
        printf("No fortunes available. Please add some to fortunes.txt.\n");
        return;
    }

    int randomIndex = rand() % count;
    printf("Your fortune: %s\n", fortunes[randomIndex].fortune);
}