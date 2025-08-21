//GEMINI-pro DATASET v1.0 Category: Robot movement control ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MOVE_FORWARD 1
#define MOVE_BACKWARD 2
#define TURN_LEFT 3
#define TURN_RIGHT 4

int main() {
    // Create a happy robot!
    char *robotName = "Happy";
    printf("Meet %s, the happy robot!\n", robotName);

    // Initialize the robot's position and orientation
    int x = 0, y = 0, orientation = 0;

    // Define the robot's happy dance moves
    int danceMoves[] = {
        MOVE_FORWARD, MOVE_FORWARD, MOVE_FORWARD,
        TURN_LEFT, MOVE_FORWARD, MOVE_FORWARD,
        TURN_RIGHT, MOVE_FORWARD, MOVE_FORWARD,
        TURN_LEFT, MOVE_BACKWARD, MOVE_BACKWARD
    };

    // Happy dance loop
    int i = 0;
    while (i < sizeof(danceMoves) / sizeof(int)) {
        switch (danceMoves[i]) {
            case MOVE_FORWARD:
                printf("%s moves forward!\n", robotName);
                y++;
                break;
            case MOVE_BACKWARD:
                printf("%s moves backward!\n", robotName);
                y--;
                break;
            case TURN_LEFT:
                printf("%s turns left!\n", robotName);
                orientation = (orientation + 1) % 4;
                break;
            case TURN_RIGHT:
                printf("%s turns right!\n", robotName);
                orientation = (orientation - 1 + 4) % 4;
                break;
        }

        i++;
    }

    // Express the robot's happiness
    printf("%s finished the dance and is very happy! :)\n", robotName);

    return 0;
}