//Falcon2-11B DATASET v1.0 Category: Procedural Space Adventure ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>

#define MAX_STARS 1000

int main() {
    srand(time(0));

    int stars = 0;
    int numStars = 0;
    int xPos = 0;
    int yPos = 0;

    while (stars < MAX_STARS) {
        stars++;
        numStars = rand() % (stars + 1);

        for (int i = 0; i < numStars; i++) {
            int starSize = rand() % (1 + (rand() % 4));
            int starX = rand() % 1000;
            int starY = rand() % 1000;

            if (starX < xPos && starY < yPos) {
                starSize = starSize * 2;
            }

            if (starX > xPos && starY < yPos) {
                starSize = starSize * 2;
            }

            if (starX < xPos && starY > yPos) {
                starSize = starSize * 2;
            }

            if (starX > xPos && starY > yPos) {
                starSize = starSize * 2;
            }

            if (starSize < 5) {
                continue;
            }

            printf("* ");
            for (int j = 0; j < starSize; j++) {
                printf(" ");
            }
            printf("\n");

            xPos = starX;
            yPos = starY;
        }
    }

    printf("\nGame Over!\n");
    return 0;
}