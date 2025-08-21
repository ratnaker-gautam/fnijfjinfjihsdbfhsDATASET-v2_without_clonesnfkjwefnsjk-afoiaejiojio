//Falcon2-11B DATASET v1.0 Category: Robot movement control ; Style: peaceful
#include <stdio.h>

int main() {
    int x = 0, y = 0;
    char direction = 'N';

    printf("The robot is facing north.\n");

    while (1) {
        switch (direction) {
            case 'N':
                if (x < 10) {
                    x++;
                    printf("The robot moves north.\n");
                } else {
                    printf("The robot reaches the north limit.\n");
                    direction = 'E';
                }
                break;
            case 'E':
                if (y < 10) {
                    y++;
                    printf("The robot moves east.\n");
                } else {
                    printf("The robot reaches the east limit.\n");
                    direction = 'S';
                }
                break;
            case 'S':
                if (x > 0) {
                    x--;
                    printf("The robot moves south.\n");
                } else {
                    printf("The robot reaches the south limit.\n");
                    direction = 'W';
                }
                break;
            case 'W':
                if (y > 0) {
                    y--;
                    printf("The robot moves west.\n");
                } else {
                    printf("The robot reaches the west limit.\n");
                    direction = 'N';
                }
                break;
            default:
                printf("Unknown direction.\n");
                break;
        }
    }

    return 0;
}