//Falcon-180B DATASET v1.0 Category: Automated Fortune Teller ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the maximum number of fortunes
#define MAX_FORTUNES 100

// Define the maximum length of a fortune
#define MAX_FORTUNE_LENGTH 80

// Define the fortune file name
#define FORTUNE_FILE "fortunes.txt"

// Function to read fortunes from the file
void read_fortunes(char fortunes[][MAX_FORTUNE_LENGTH]) {
    FILE *file;
    int i = 0;

    // Open the fortune file for reading
    file = fopen(FORTUNE_FILE, "r");
    if (file == NULL) {
        printf("Error: could not open %s\n", FORTUNE_FILE);
        exit(1);
    }

    // Read fortunes from the file
    while (fgets(fortunes[i], MAX_FORTUNE_LENGTH, file)!= NULL) {
        i++;
        if (i == MAX_FORTUNES) {
            break;
        }
    }

    // Close the fortune file
    fclose(file);
}

// Function to print a random fortune
void print_fortune(char fortunes[][MAX_FORTUNE_LENGTH]) {
    int index;

    // Generate a random index
    srand(time(NULL));
    index = rand() % MAX_FORTUNES;

    // Print the selected fortune
    printf("%s\n", fortunes[index]);
}

int main(int argc, char *argv[]) {
    char fortunes[MAX_FORTUNES][MAX_FORTUNE_LENGTH];

    // Read fortunes from the file
    read_fortunes(fortunes);

    // Print a random fortune
    print_fortune(fortunes);

    return 0;
}