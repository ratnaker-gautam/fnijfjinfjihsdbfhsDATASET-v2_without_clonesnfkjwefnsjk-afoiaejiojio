//GPT-4o-mini DATASET v1.0 Category: Automated Fortune Teller ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_FORTUNES 10
#define BUFFER_SIZE 256

// Function declarations
void displayTitle();
void getFortune(char *fortune);
void displayFortune(const char *fortune);
void saveFortuneToFile(const char *fortune, const char *filename);

int main() {
    char fortune[BUFFER_SIZE];
    char filename[] = "fortunes.txt";

    // Seed random number generator
    srand(time(NULL));

    // Display title
    displayTitle();

    // Get a random fortune and display it
    getFortune(fortune);
    displayFortune(fortune);

    // Save fortune to a file
    saveFortuneToFile(fortune, filename);

    return 0;
}

// Function to display the title of Fortune Teller
void displayTitle() {
    printf("*****************************\n");
    printf("      Automated Fortune Teller\n");
    printf("*****************************\n");
}

// Function to retrieve a random fortune from a predefined list
void getFortune(char *fortune) {
    const char *fortunes[MAX_FORTUNES] = {
        "You will find great fortune in your future.",
        "An old friend will reappear in your life soon.",
        "You will embark on a new adventure.",
        "A financial opportunity is coming your way.",
        "You will soon meet someone special.",
        "Happiness comes from within. Trust in yourself.",
        "A challenge will soon make you stronger.",
        "You will receive unexpected good news.",
        "Expect significant personal growth.",
        "Help will come from an unexpected place."
    };

    int randomIndex = rand() % MAX_FORTUNES;
    strcpy(fortune, fortunes[randomIndex]);
}

// Function to display the fortune to the user
void displayFortune(const char *fortune) {
    printf("Your fortune:\n");
    printf("\"%s\"\n", fortune);
}

// Function to save the fortune to a file
void saveFortuneToFile(const char *fortune, const char *filename) {
    FILE *file = fopen(filename, "a");
    if (file == NULL) {
        fprintf(stderr, "Error opening file %s\n", filename);
        return;
    }
    
    // Save the fortune with timestamp
    time_t now;
    time(&now);
    fprintf(file, "Timestamp: %sFortune: \"%s\"\n\n", ctime(&now), fortune);

    fclose(file);
    printf("Your fortune has been saved to %s\n", filename);
}