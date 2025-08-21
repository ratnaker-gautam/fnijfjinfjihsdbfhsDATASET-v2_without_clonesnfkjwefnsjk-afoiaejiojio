//Gemma-7B DATASET v1.0 Category: Robot movement control ; Style: artistic
#include <stdio.h>
#include <stdlib.h>

#define DELAY 50

void draw_circle(int x, int y, int r) {
    for (int i = x - r; i <= x + r; i++) {
        for (int j = y - r; j <= y + r; j++) {
            if ( (i - x) * (i - x) + (j - y) * (j - y) <= r * r ) {
                printf("o");
            } else {
                printf(".");
            }
        }
    }
}

int main() {
    system("clear");

    // Draw a red circle
    draw_circle(10, 10, 5);
    printf("\n");

    // Move the C-Robot forward
    printf("C-Robot is moving forward...\n");

    // Sleep for a while
    sleep(DELAY);

    // Draw a green circle
    draw_circle(15, 10, 5);
    printf("\n");

    // Move the C-Robot right
    printf("C-Robot is moving right...\n");

    // Sleep for a while
    sleep(DELAY);

    // Draw a blue circle
    draw_circle(20, 10, 5);
    printf("\n");

    // Move the C-Robot backward
    printf("C-Robot is moving backward...\n");

    // Sleep for a while
    sleep(DELAY);

    // Draw a yellow circle
    draw_circle(10, 15, 5);
    printf("\n");

    // Move the C-Robot left
    printf("C-Robot is moving left...\n");

    // Sleep for a while
    sleep(DELAY);

    return 0;
}