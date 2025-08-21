//Falcon-180B DATASET v1.0 Category: Automated Fortune Teller ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_FORTUNES 100
#define MAX_LENGTH 80

// Fortune structure
typedef struct {
    char text[MAX_LENGTH];
} Fortune;

// Function prototypes
void loadFortunes(Fortune fortunes[]);
Fortune getRandomFortune(Fortune fortunes[], int count);

int main() {
    Fortune fortunes[MAX_FORTUNES];
    int count = 0;

    // Load fortunes from file
    loadFortunes(fortunes);

    // Get a random fortune
    Fortune randomFortune = getRandomFortune(fortunes, count);

    // Print the fortune
    printf("Your fortune is:\n%s\n", randomFortune.text);

    return 0;
}

// Load fortunes from file
void loadFortunes(Fortune fortunes[]) {
    FILE *file;
    char line[MAX_LENGTH];
    int i = 0;

    // Open the file
    file = fopen("fortunes.txt", "r");
    if (file == NULL) {
        printf("Error: could not open fortunes file.\n");
        exit(1);
    }

    // Read each line into an array
    while (fgets(line, MAX_LENGTH, file)!= NULL) {
        strncpy(fortunes[i].text, line, MAX_LENGTH);
        i++;
    }

    // Close the file
    fclose(file);
}

// Get a random fortune
Fortune getRandomFortune(Fortune fortunes[], int count) {
    int index;

    // Generate a random number between 0 and count-1
    srand(time(NULL));
    index = rand() % count;

    return fortunes[index];
}