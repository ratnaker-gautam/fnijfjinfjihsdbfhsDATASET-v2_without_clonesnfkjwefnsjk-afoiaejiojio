//Falcon-180B DATASET v1.0 Category: Automated Fortune Teller ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Function to generate a random number between min and max (inclusive)
int rand_int(int min, int max) {
    return rand() % (max - min + 1) + min;
}

// Function to print a random fortune
void print_fortune(int fortune_index) {
    const char* fortunes[] = {
        "You will have a great day today!",
        "A new opportunity is coming your way.",
        "You will meet someone special soon.",
        "Success is in your future.",
        "You will receive good news today.",
        "Your hard work will pay off.",
        "You will find happiness in unexpected places.",
        "Your dreams will come true.",
        "You will overcome any obstacles in your path.",
        "You will be blessed with good health."
    };

    printf("Your fortune is: %s\n", fortunes[fortune_index]);
}

int main() {
    // Seed the random number generator with the current time
    srand(time(NULL));

    // Print a welcome message
    printf("Welcome to the Automated Fortune Teller!\n\n");

    // Loop until the user wants to quit
    while (1) {
        printf("Would you like a fortune? (y/n): ");
        char choice = tolower(getchar());

        if (choice == 'n') {
            printf("Thank you for using the Automated Fortune Teller!\n");
            break;
        } else if (choice!= 'y') {
            printf("Invalid choice. Please try again.\n");
            continue;
        }

        // Generate a random fortune
        int fortune_index = rand_int(0, 9);

        // Print the fortune
        print_fortune(fortune_index);
    }

    return 0;
}