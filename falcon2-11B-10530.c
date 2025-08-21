//Falcon2-11B DATASET v1.0 Category: Geometric algorithms ; Style: random
#include <stdio.h>
#include <math.h>

int main() {
    // Define the endpoints of the line
    int x1 = 0;
    int y1 = 0;
    int x2 = 100;
    int y2 = 100;

    // Calculate the slope of the line
    double m = (double) (y2 - y1) / (double) (x2 - x1);

    // Calculate the y-intercept of the line
    double b = y1 - m * x1;

    // Initialize variables
    int x = x1;
    int y = y1;
    int dy = abs(y2 - y1);
    int dx = abs(x2 - x1);
    int error = 0;

    // Draw the line
    while (x <= x2 && y <= y2) {
        // Check if the current point is inside the line segment
        if (x > x1 && y > y1 && x <= x2 && y <= y2) {
            // Check if the current point is on the left or right side of the line
            if (x <= x1 + m * dy) {
                // Current point is on the left side
                printf("(%d,%d) ", x, y);
                y++;
            } else {
                // Current point is on the right side
                printf("(%d,%d) ", x, y);
                x++;
            }
        } else {
            // Check if the current point is above or below the line
            if (y <= y1 + m * dx) {
                // Current point is above the line
                printf("(%d,%d) ", x, y);
                x++;
            } else {
                // Current point is below the line
                printf("(%d,%d) ", x, y);
                y--;
            }
        }

        // Update variables
        error += dy - dx;
        if (error > -dy && error < dx) {
            dy += -2 * dx;
            dx += 2 * dy;
        }
    }

    // Return 0 to indicate successful execution
    return 0;
}