//GEMINI-pro DATASET v1.0 Category: GPS Navigation Simulation ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// A plethora of destinations to explore!
char *destinations[] = {
    "Sun-kissed Beach",
    "Tranquil Forest",
    "Majestic Mountain",
    "Sparkling Lake",
    "Lively City"
};

// Your trusty vehicle, ready for the journey
char *vehicle = "Reliable Roadster";

// A captivating welcome message to set the mood
void welcome() {
    printf("Welcome aboard the %s! Let's embark on a joyous navigation adventure!\n", vehicle);
}

// Randomly select a destination for a touch of spontaneity
char *chooseDestination() {
    srand(time(NULL));
    int index = rand() % 5;
    return destinations[index];
}

// Display the navigation instructions with a touch of whimsy
void navigate(char *destination) {
    printf("Set course for %s, where dreams take flight!\n", destination);
    printf("Buckle up and prepare for a delightful journey filled with surprises.\n");
}

// Query the user for input, embracing their navigational choices
char *getUserInput() {
    char input[20];
    printf("Enter your desired destination (or type 'quit' to end the journey): ");
    scanf("%s", input);
    return input;
}

// Handle the user's input with grace and enthusiasm
void processInput(char *input) {
    if (strcmp(input, "quit") == 0) {
        printf("Thank you for joining us on this extraordinary adventure. Safe travels!\n");
    } else {
        navigate(input);
    }
}

int main() {
    welcome();

    char *destination;
    do {
        destination = chooseDestination();
        processInput(destination);
    } while (strcmp(destination, "quit") != 0);

    return 0;
}