//LLAMA2-13B DATASET v1.0 Category: Game ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_SURPRISE 10

// Function to generate a random surprise
int generate_surprise(void) {
    int i, j, k;
    int surprises[MAX_SURPRISE];

    // Initialize the surprise array with random values
    for (i = 0; i < MAX_SURPRISE; i++) {
        surprises[i] = rand() % 10;
    }

    // Shuffle the surprise array
    for (i = 0; i < MAX_SURPRISE; i++) {
        for (j = 0; j < MAX_SURPRISE; j++) {
            k = rand() % (i + 1);
            surprises[i] = surprises[k];
            surprises[k] = i;
        }
    }

    // Return the first surprise from the shuffled array
    return surprises[0];
}

int main(void) {
    int surprise;

    // Loop until the user guesses the surprise
    while (1) {
        // Generate a new surprise
        surprise = generate_surprise();

        // Print the surprise and ask the user to guess
        printf("Surprise! You have won a %d!\n", surprise);
        printf("Do you want to guess what the surprise is? (y/n): ");

        // Check if the user wants to guess
        if (getchar() == 'y' || getchar() == 'Y') {
            break;
        }
    }

    // Print the final message and exit
    printf("Congratulations! You guessed the surprise correctly!\n");
    return 0;
}