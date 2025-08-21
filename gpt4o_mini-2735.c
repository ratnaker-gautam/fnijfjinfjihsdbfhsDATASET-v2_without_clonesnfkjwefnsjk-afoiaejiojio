//GPT-4o-mini DATASET v1.0 Category: Automated Fortune Teller ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_FORTUNES 10
#define MAX_NAME_LEN 30

// Structure to hold a fortune
typedef struct {
    char *fortune;
} Fortune;

// Function declarations
void initializeFortunes(Fortune fortunes[]);
void getUserInput(char *name);
void displayFortune(Fortune *fortunes, int index);

int main() {
    Fortune fortunes[MAX_FORTUNES];
    char userName[MAX_NAME_LEN];
    
    // Initialize random seed
    srand(time(NULL));

    // Initialize the fortunes array
    initializeFortunes(fortunes);
    
    // Get user's name
    getUserInput(userName);

    // Display a random fortune
    int randomIndex = rand() % MAX_FORTUNES;
    printf("\nHello, %s! Here is your fortune for today:\n", userName);
    displayFortune(fortunes, randomIndex);
    
    // Free allocated memory for fortunes
    for (int i = 0; i < MAX_FORTUNES; i++) {
        free(fortunes[i].fortune);
    }

    return 0;
}

// Function to initialize fortunes
void initializeFortunes(Fortune fortunes[]) {
    fortunes[0].fortune = malloc(100 * sizeof(char));
    fortunes[1].fortune = malloc(100 * sizeof(char));
    fortunes[2].fortune = malloc(100 * sizeof(char));
    fortunes[3].fortune = malloc(100 * sizeof(char));
    fortunes[4].fortune = malloc(100 * sizeof(char));
    fortunes[5].fortune = malloc(100 * sizeof(char));
    fortunes[6].fortune = malloc(100 * sizeof(char));
    fortunes[7].fortune = malloc(100 * sizeof(char));
    fortunes[8].fortune = malloc(100 * sizeof(char));
    fortunes[9].fortune = malloc(100 * sizeof(char));

    snprintf(fortunes[0].fortune, 100, "You will find something you lost.");
    snprintf(fortunes[1].fortune, 100, "Today is a good day to start a new venture.");
    snprintf(fortunes[2].fortune, 100, "Expect a surprise from an old friend.");
    snprintf(fortunes[3].fortune, 100, "You will meet someone special soon.");
    snprintf(fortunes[4].fortune, 100, "Great abundance is headed your way.");
    snprintf(fortunes[5].fortune, 100, "Keep an open mind — new opportunities await.");
    snprintf(fortunes[6].fortune, 100, "Your hard work will soon pay off.");
    snprintf(fortunes[7].fortune, 100, "A pleasant surprise is in store for you.");
    snprintf(fortunes[8].fortune, 100, "Expect a small yet delightful windfall.");
    snprintf(fortunes[9].fortune, 100, "You will soon receive good news.");
}

// Function to get user's input
void getUserInput(char *name) {
    printf("Please enter your name: ");
    fgets(name, MAX_NAME_LEN, stdin);
    name[strcspn(name, "\n")] = '\0'; // Remove the newline character
}

// Function to display fortune
void displayFortune(Fortune *fortunes, int index) {
    printf("%s\n", fortunes[index].fortune);
}