//GPT-4o-mini DATASET v1.0 Category: Automated Fortune Teller ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Function to display a title
void displayTitle() {
    printf("*********************************\n");
    printf("* Welcome to the Automated      *\n");
    printf("* Fortune Teller!               *\n");
    printf("*********************************\n");
}

// Function to generate a random fortune
const char* getFortune() {
    const char* fortunes[] = {
        "You will find great success in your career soon.",
        "A thrilling time is in your immediate future.",
        "You will be invited to an exciting event soon.",
        "Your hard work will finally be recognized.",
        "A new friendship will bring happiness.",
        "Expect a pleasant surprise today.",
        "Your challenges will soon turn into opportunities.",
        "You will come across an interesting opportunity, don't hesitate!",
        "Traveling will bring you joy and excitement.",
        "Believe in yourself, as great things are ahead."
    };
    int numberOfFortunes = sizeof(fortunes) / sizeof(fortunes[0]);
    return fortunes[rand() % numberOfFortunes];
}

// Function to display future predictions
void displayFortune(const char* name) {
    printf("\nHello, %s! Your fortune:\n", name);
    printf("------------------------------------------------\n");
    printf("%s\n", getFortune());
    printf("------------------------------------------------\n");
}

// Function to ask for user's details
void askForDetails(char* name, int nameSize) {
    printf("Please enter your name: ");
    fgets(name, nameSize, stdin);
    // Remove the newline character if present
    size_t len = strlen(name);
    if (len > 0 && name[len - 1] == '\n') {
        name[len - 1] = '\0';
    }
}

// Function to give the user an option to play again
int askToPlayAgain() {
    char answer[3];
    printf("\nWould you like to receive another fortune? (yes/no): ");
    fgets(answer, sizeof(answer), stdin);
    // Check if the user inputs 'yes' or 'no'
    if (strncmp(answer, "yes", 3) == 0 || strncmp(answer, "YES", 3) == 0) {
        return 1; // User wants to play again
    } 
    return 0; // User does not want to play again
}

// Main program to execute the fortune teller
int main() {
    srand(time(0)); // Seed for random number generation
    char name[100];
    displayTitle();
    
    // Main loop
    do {
        askForDetails(name, sizeof(name));
        displayFortune(name);
    } while (askToPlayAgain());

    printf("\nThank you for visiting the Automated Fortune Teller. Have a great day!\n");
    return 0;
}