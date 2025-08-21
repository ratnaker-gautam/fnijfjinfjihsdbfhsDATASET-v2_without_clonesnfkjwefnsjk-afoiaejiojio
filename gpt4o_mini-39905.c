//GPT-4o-mini DATASET v1.0 Category: Physics simulation ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define GRAVITY 9.81
#define RESTITUTION 0.9
#define INITIAL_HEIGHT 40.0
#define TIME_INTERVAL 0.1
#define MAX_BOUNCES 20

void printBouncingBall(double height) {
    int space = (int)(height / 2); // Scale height for display
    for (int i = 0; i < 25; ++i) {
        if (i == space) {
            printf("   O   \n"); // The ball represented by 'O'
        } else {
            printf("       \n"); // Empty space
        }
    }
    printf(" - - - - \n"); // Ground level
}

int main() {
    double height = INITIAL_HEIGHT; // Initial height of the ball
    double velocity = 0.0;          // Initial velocity
    int bounces = 0;                 // Bounce counter
    
    printf("🎉 Welcome to the Bouncing Ball Simulation! 🎉\n");
    printf("Watch the ball bounce down and up with gravity!\n");
    printf("Initial height: %.2f meters\n", INITIAL_HEIGHT);
    
    while (bounces < MAX_BOUNCES && height > 0.01) { // Check for max bounces and height
    
        printf("\nBounce %d:\n", bounces + 1);
        
        // Update height and velocity due to gravity
        while (height > 0) {
            printBouncingBall(height);
            usleep(100000); // Pause for a moment (0.1s)
            height -= (velocity * TIME_INTERVAL) + (0.5 * GRAVITY * TIME_INTERVAL * TIME_INTERVAL); // Calculate new height
            velocity += GRAVITY * TIME_INTERVAL;  // Increase the velocity due to gravity
        }

        // Ball hits the ground
        printf("💥 The ball hit the ground! 💥\n");

        // Bounce calculation after hitting the ground
        height = 0 - (height); // Set height to zero
        velocity = -velocity * RESTITUTION; // Reverse velocity with restitution factor
        
        if(height < 0.01) {
            printf("The ball came to rest after %d bounces. 🎈\n", bounces + 1);
            break; // End the simulation if the height is too low
        }
        
        bounces++; // Increment bounce count
    }

    printf("🎊 Thank you for watching the Bouncing Ball Simulation! 🎊\n");
    return 0;
}