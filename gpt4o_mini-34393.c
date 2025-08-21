//GPT-4o-mini DATASET v1.0 Category: Automated Fortune Teller ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define NUM_FORTUNES 10
#define MAX_FORTUNE_LENGTH 256

typedef struct {
    char fortune[MAX_FORTUNE_LENGTH];
} Fortune;

void initializeFortunes(Fortune fortunes[]);
void printRandomFortune(Fortune fortunes[]);
void getUserInput();
void displayInstructions();

int main() {
    Fortune fortunes[NUM_FORTUNES];
    
    // Initialize the fortunes
    initializeFortunes(fortunes);
    
    // Display instructions for the user
    displayInstructions();
    
    // Continuously get user input and display fortunes
    while (1) {
        getUserInput();
        printRandomFortune(fortunes);
    }
    
    return 0;
}

void initializeFortunes(Fortune fortunes[]) {
    strcpy(fortunes[0].fortune, "You will find great happiness in unexpected places.");
    strcpy(fortunes[1].fortune, "A thrilling time is in your near future.");
    strcpy(fortunes[2].fortune, "Your hard work will soon pay off.");
    strcpy(fortunes[3].fortune, "An exciting opportunity is heading your way.");
    strcpy(fortunes[4].fortune, "You will make a new friend today.");
    strcpy(fortunes[5].fortune, "Adventure awaits you at every turn.");
    strcpy(fortunes[6].fortune, "You are capable of achieving great things.");
    strcpy(fortunes[7].fortune, "Your creativity will earn you recognition.");
    strcpy(fortunes[8].fortune, "Love is on the horizon for you.");
    strcpy(fortunes[9].fortune, "You will overcome the challenges you face.");
}

void printRandomFortune(Fortune fortunes[]) {
    srand(time(NULL)); // Seed the random number generator
    int randomIndex = rand() % NUM_FORTUNES; // Get a random index
    printf("\nYour fortune: %s\n", fortunes[randomIndex].fortune);
}

void getUserInput() {
    char input[10];
    printf("Press Enter to receive your fortune... (type 'exit' to quit)\n");
    fgets(input, sizeof(input), stdin);
    
    // Check if user wants to exit
    if (strncmp(input, "exit", 4) == 0) {
        printf("Thank you for using the Fortune Teller. Goodbye!\n");
        exit(0);
    }
}

void displayInstructions() {
    printf("Welcome to the Future-Proof Fortune Teller!\n");
    printf("This program will unveil some hidden secrets of your future.\n");
    printf("At any time, you can type 'exit' to quit the program.\n");
}