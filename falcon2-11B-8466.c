//Falcon2-11B DATASET v1.0 Category: Robot movement control ; Style: ephemeral
#include <stdio.h>

int main() {
    int x = 0;
    int y = 0;
    int heading = 0; // 0 is north, 90 is east, 180 is south, 270 is west

    while (1) {
        printf("x: %d, y: %d, heading: %d\n", x, y, heading);

        // Move forward
        if (heading == 0) {
            x++;
        } else if (heading == 90) {
            y--;
        } else if (heading == 180) {
            x--;
        } else if (heading == 270) {
            y++;
        }

        // Rotate left
        if (heading == 0) {
            heading = 270;
        } else if (heading == 270) {
            heading = 180;
        } else if (heading == 180) {
            heading = 90;
        } else if (heading == 90) {
            heading = 0;
        }

        // Move backward
        if (heading == 0) {
            x--;
        } else if (heading == 90) {
            y++;
        } else if (heading == 180) {
            x++;
        } else if (heading == 270) {
            y--;
        }

        // Rotate right
        if (heading == 0) {
            heading = 90;
        } else if (heading == 90) {
            heading = 180;
        } else if (heading == 180) {
            heading = 270;
        } else if (heading == 270) {
            heading = 0;
        }

        // Stop
        if (heading == 0) {
            break;
        }
    }

    return 0;
}