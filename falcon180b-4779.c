//Falcon-180B DATASET v1.0 Category: Automated Fortune Teller ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_FORTUNES 100

// Struct to hold fortunes
typedef struct {
    char text[80];
} Fortune;

// Function prototypes
void loadFortunes(Fortune fortunes[]);
Fortune getRandomFortune(Fortune fortunes[]);

int main() {
    Fortune fortunes[MAX_FORTUNES];
    int choice;
    char input[10];

    // Load fortunes from file
    loadFortunes(fortunes);

    // Main loop
    while(1) {
        printf("Welcome to the Automated Fortune Teller!\n");
        printf("Please enter your choice:\n");
        printf("1. Get a fortune\n");
        printf("2. Exit\n");
        scanf("%d", &choice);

        switch(choice) {
            case 1:
                // Get a random fortune
                Fortune fortune = getRandomFortune(fortunes);
                printf("Your fortune is: %s\n", fortune.text);
                break;
            case 2:
                printf("Thank you for using the Automated Fortune Teller!\n");
                exit(0);
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }

    return 0;
}

// Load fortunes from file
void loadFortunes(Fortune fortunes[]) {
    FILE *file;
    char line[80];
    int i = 0;

    file = fopen("fortunes.txt", "r");

    if(file == NULL) {
        printf("Error: could not open fortunes file.\n");
        exit(1);
    }

    // Read fortunes from file
    while(fgets(line, 80, file)!= NULL && i < MAX_FORTUNES) {
        strcpy(fortunes[i].text, line);
        i++;
    }

    fclose(file);
}

// Get a random fortune
Fortune getRandomFortune(Fortune fortunes[]) {
    int index;

    // Seed random number generator with current time
    srand(time(NULL));

    // Get random index within range of fortunes array
    index = rand() % MAX_FORTUNES;

    return fortunes[index];
}