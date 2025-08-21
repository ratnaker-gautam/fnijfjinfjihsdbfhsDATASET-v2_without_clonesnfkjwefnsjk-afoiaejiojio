//Falcon2-11B DATASET v1.0 Category: Automated Fortune Teller ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Structure for a fortune
typedef struct {
    char* message;
    int category;
} fortune;

// Function to generate a random fortune
fortune generate_fortune() {
    fortune fortune;

    // Get a random category
    fortune.category = rand() % 3;

    // Get a random message
    switch (fortune.category) {
        case 0:
            fortune.message = "You will find true love soon.";
            break;
        case 1:
            fortune.message = "Your hard work will pay off in the end.";
            break;
        case 2:
            fortune.message = "You will have a prosperous future.";
            break;
        default:
            fortune.message = "Something went wrong. Please try again.";
    }

    return fortune;
}

// Function to print a fortune
void print_fortune(fortune fortune) {
    printf("%d. %s\n", fortune.category, fortune.message);
}

// Main function
int main() {
    // Generate a fortune
    fortune fortune = generate_fortune();

    // Print the fortune
    print_fortune(fortune);

    return 0;
}