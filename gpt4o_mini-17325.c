//GPT-4o-mini DATASET v1.0 Category: Robot movement control ; Style: energetic
#include <stdio.h>
#include <unistd.h>

// Function prototypes
void moveForward(int steps);
void moveBackward(int steps);
void turnLeft(int degrees);
void turnRight(int degrees);
void printMessage(const char *message);

// Main program
int main() {
    printMessage("🚀 Welcome to the Robot Movement Control Program! 🚀");
    
    moveForward(5);
    turnRight(90);
    moveForward(3);
    turnLeft(45);
    moveBackward(2);
    turnRight(135);
    moveForward(4);
    
    // Finishing up
    printMessage("🎉 The robot has completed its mission! 🎉");
    
    return 0;
}

void moveForward(int steps) {
    for (int i = 0; i < steps; i++) {
        printf("💨 Moving forward step %d...\n", i + 1);
        sleep(1); // Simulate time taken for each step
    }
}

void moveBackward(int steps) {
    for (int i = 0; i < steps; i++) {
        printf("🔙 Moving backward step %d...\n", i + 1);
        sleep(1); // Simulate time taken for each step
    }
}

void turnLeft(int degrees) {
    printf("↙️ Turning left %d degrees...\n", degrees);
    sleep(1); // Simulate the turn
}

void turnRight(int degrees) {
    printf("↘️ Turning right %d degrees...\n", degrees);
    sleep(1); // Simulate the turn
}

void printMessage(const char *message) {
    printf("%s\n", message);
}