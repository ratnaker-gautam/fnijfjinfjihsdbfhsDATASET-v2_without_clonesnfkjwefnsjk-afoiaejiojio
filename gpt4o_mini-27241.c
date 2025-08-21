//GPT-4o-mini DATASET v1.0 Category: Automated Fortune Teller ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_FORTUNES 10

// Struct to represent a fortune
typedef struct {
    int id;
    char *message;
} Fortune;

// Function to initialize fortunes
void initializeFortunes(Fortune fortunes[]) {
    fortunes[0].id = 1;
    fortunes[0].message = "You will find great success in your career.";
    
    fortunes[1].id = 2;
    fortunes[1].message = "A new opportunity will present itself.";
    
    fortunes[2].id = 3;
    fortunes[2].message = "A loved one will bring you joy.";
    
    fortunes[3].id = 4;
    fortunes[3].message = "Adventure awaits you, go explore.";
    
    fortunes[4].id = 5;
    fortunes[4].message = "Expect a pleasant surprise soon.";
    
    fortunes[5].id = 6;
    fortunes[5].message = "A mysterious stranger will change your life.";
    
    fortunes[6].id = 7;
    fortunes[6].message = "Patience is the key to your happiness.";
    
    fortunes[7].id = 8;
    fortunes[7].message = "Your creativity will easily shine through.";
    
    fortunes[8].id = 9;
    fortunes[8].message = "A financial gain is in your future.";
    
    fortunes[9].id = 10;
    fortunes[9].message = "Your kindness will be repaid in unexpected ways.";
}

// Function to select a random fortune
char* getRandomFortune(Fortune fortunes[]) {
    srand(time(NULL)); // Seed the random number generator
    int randomIndex = rand() % MAX_FORTUNES; // Random index based on number of fortunes
    return fortunes[randomIndex].message; // Return the randomly selected fortune
}

// Function to display the fortune
void displayFortune() {
    Fortune fortunes[MAX_FORTUNES];
    initializeFortunes(fortunes); // Initialize the fortunes

    char *fortune = getRandomFortune(fortunes); // Get a random fortune
    printf("Your fortune for today is:\n");
    printf("\"%s\"\n", fortune);
}

// Function to show program's usage
void showUsage() {
    printf("Welcome to the Automated Fortune Teller!\n");
    printf("Press 'Enter' to receive your fortune or type 'exit' to quit.\n");
}

// Main function
int main() {
    char userInput[10];

    showUsage(); // Show the usage instructions

    while (1) {
        printf("Your input: ");
        fgets(userInput, sizeof(userInput), stdin); // Read user input
        
        // Check if the user wants to exit
        if (userInput[0] == 'e' || userInput[0] == 'E') {
            printf("Thank you for visiting the Automated Fortune Teller! Goodbye!\n");
            break; // Exit the loop
        }

        // Display the fortune otherwise
        displayFortune();
    }

    return 0; // Exit program successfully
}