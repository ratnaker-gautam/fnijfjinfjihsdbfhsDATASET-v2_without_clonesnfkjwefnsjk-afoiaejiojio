//Code Llama-13B DATASET v1.0 Category: Haunted House Simulator ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Function to generate a random integer between min and max
int rand_int(int min, int max) {
    return min + rand() % (max - min + 1);
}

// Function to simulate the haunted house
void haunted_house() {
    // Set the seed for rand()
    srand(time(NULL));

    // Initialize the current location
    int location = 0;

    // Loop until the player reaches the exit
    while (location != 5) {
        // Print the current location
        printf("You are in room %d.\n", location + 1);

        // Generate a random number between 1 and 5
        int action = rand_int(1, 5);

        // Depending on the action, perform the corresponding action
        switch (action) {
            case 1:
                // Move forward
                location++;
                break;
            case 2:
                // Move backward
                location--;
                break;
            case 3:
                // Turn left
                location = (location + 4) % 5;
                break;
            case 4:
                // Turn right
                location = (location + 1) % 5;
                break;
            case 5:
                // Stay in the same room
                break;
        }

        // Print the action taken
        printf("You took action %d.\n", action);

        // Check if the player has reached the exit
        if (location == 5) {
            printf("You have reached the exit!\n");
            break;
        }

        // Print a newline to separate each iteration
        printf("\n");
    }
}

int main() {
    // Call the haunted house function
    haunted_house();

    return 0;
}