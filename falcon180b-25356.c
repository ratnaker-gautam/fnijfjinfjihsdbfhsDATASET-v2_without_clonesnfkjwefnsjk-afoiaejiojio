//Falcon-180B DATASET v1.0 Category: Automated Fortune Teller ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_FORTUNES 100

// Fortune structure
typedef struct {
    char text[80];
} Fortune;

// Function prototypes
void generateFortunes(Fortune fortunes[]);
void printFortune(Fortune fortune);

int main() {
    Fortune fortunes[NUM_FORTUNES];
    generateFortunes(fortunes);

    int choice;
    do {
        printf("Welcome to the Automated Fortune Teller!\n");
        printf("Please choose a number between 1 and %d:\n", NUM_FORTUNES);
        scanf("%d", &choice);
        if (choice >= 1 && choice <= NUM_FORTUNES) {
            printFortune(fortunes[choice - 1]);
        } else {
            printf("Invalid choice. Please try again.\n");
        }
    } while (1);

    return 0;
}

// Generates random fortunes and stores them in an array
void generateFortunes(Fortune fortunes[]) {
    srand(time(NULL));

    for (int i = 0; i < NUM_FORTUNES; i++) {
        fortunes[i].text[0] = '\0'; // Initialize text to empty string
        int length = rand() % 80 + 1; // Randomly choose length between 1 and 80
        for (int j = 0; j < length; j++) {
            char c = rand() % 26 + 'a'; // Randomly choose lowercase letter
            fortunes[i].text[j] = c;
        }
        fortunes[i].text[length] = '\0'; // Terminate string with null character
    }
}

// Prints a fortune to the console
void printFortune(Fortune fortune) {
    printf("Your fortune is:\n%s\n", fortune.text);
}