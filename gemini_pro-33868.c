//GEMINI-pro DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void playHonkHonk(int honks) {
    while (honks--) {
        printf("HONK! ");
    }
}

int main() {
    // Seed the random number generator with a silly joke
    srand(time(NULL) ^ 42);

    // Our trusty RC car
    struct car {
        int speed;
        int direction;  // 0 = forward, 1 = backward
        int honked;
    } car = {0, 0, 0};

    // A list of funny commands
    char* commands[] = {"GO", "BACK", "SPIN", "HONK", "CRASH"};

    // Drive around until we crash
    while (1) {
        // Get a random command
        int command = rand() % 5;

        // Execute the command
        switch (command) {
            case 0:  // GO
                printf("Vroom! ");
                car.speed++;
                break;
            case 1:  // BACK
                printf("Beep! Beep! ");
                car.direction = !car.direction;
                break;
            case 2:  // SPIN
                printf("Whee! ");
                car.direction = rand() % 2;
                break;
            case 3:  // HONK
                printf("HONK! HONK! ");
                car.honked++;
                playHonkHonk(rand() % 3);
                break;
            case 4:  // CRASH
                printf("OOPS! ");
                car.speed = 0;
                break;
        }

        // Print the car's status
        printf("Speed: %d, Direction: %s, Honked: %d\n",
               car.speed, car.direction ? "Backward" : "Forward", car.honked);
    }

    return 0;
}