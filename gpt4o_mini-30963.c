//GPT-4o-mini DATASET v1.0 Category: Automated Fortune Teller ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define NUM_FORTUNES 10
#define MAX_FORTUNE_LENGTH 256

// Struct to hold fortune data
typedef struct {
    int id;
    char message[MAX_FORTUNE_LENGTH];
} Fortune;

// Function prototypes
void displayMenu();
void printFortune(Fortune fortune);
void loadFortunes(Fortune fortunes[]);
void chooseFortune(Fortune fortunes[], int numFortunes);

int main() {
    Fortune fortunes[NUM_FORTUNES];
    
    // Load fortunes from the text
    loadFortunes(fortunes);
    
    int choice;
    do {
        displayMenu();
        scanf("%d", &choice);
        
        if(choice == 1) {
            chooseFortune(fortunes, NUM_FORTUNES);
        } else if(choice != 0) {
            printf("Invalid choice, please try again.\n");
        }
        
    } while(choice != 0);
    
    printf("Thank you for using the Automated Fortune Teller. Goodbye!\n");
    return 0;
}

// Function to display the menu
void displayMenu() {
    printf("\n=== Automated Fortune Teller ===\n");
    printf("1. Get your fortune\n");
    printf("0. Exit\n");
    printf("Please enter your choice: ");
}

// Function to print a given fortune
void printFortune(Fortune fortune) {
    printf("\nYour fortune - %d: %s\n", fortune.id, fortune.message);
}

// Function to load fortunes into an array
void loadFortunes(Fortune fortunes[]) {
    // Sample fortunes
    const char *fortuneMessages[NUM_FORTUNES] = {
        "You will find happiness in unexpected places.",
        "A thrilling opportunity will come your way soon.",
        "Expect to meet someone special in the near future.",
        "Adventure awaits you, take that leap.",
        "You will soon achieve your goals.",
        "Remember to be yourself; your authenticity will be rewarded.",
        "A financial opportunity will present itself; be ready.",
        "Your efforts in a project will bring about recognition.",
        "Changes are coming; embrace them with open arms.",
        "A surprise gift is on its way to you!"
    };

    // Load messages into the fortunes array
    for(int i = 0; i < NUM_FORTUNES; ++i) {
        fortunes[i].id = i + 1;
        strncpy(fortunes[i].message, fortuneMessages[i], MAX_FORTUNE_LENGTH);
    }
}

// Function to choose a random fortune from the array
void chooseFortune(Fortune fortunes[], int numFortunes) {
    srand(time(NULL)); // Seed the random number generator
    int randomIndex = rand() % numFortunes; // Generate a random index
    printFortune(fortunes[randomIndex]); // Print the selected fortune
}