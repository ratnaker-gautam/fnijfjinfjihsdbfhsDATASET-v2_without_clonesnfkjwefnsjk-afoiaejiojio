//Falcon2-11B DATASET v1.0 Category: Robot movement control ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>

int main(void) {
    int x = 0, y = 0;
    int dx = 1, dy = 1;
    int dir = 0;
    int obstacle;

    printf("The robot's journey begins in the vast desert of the mind.\n");

    while (1) {
        if (dir == 0) {
            obstacle = rand() % 10;
            if (obstacle == 0) {
                printf("The robot encounters a mirage in the desert, but it does not fool it.\n");
                dir = 2;
            } else if (obstacle > 2) {
                printf("The robot encounters a cactus in the desert, and it must navigate around it.\n");
                if (x >= 0 && x <= 20) {
                    printf("The robot moves north, avoiding the cactus.\n");
                    x += dx;
                } else if (x >= 21 && x <= 40) {
                    printf("The robot moves east, avoiding the cactus.\n");
                    y += dy;
                } else if (x >= 41 && x <= 60) {
                    printf("The robot moves south, avoiding the cactus.\n");
                    x -= dx;
                } else if (x >= 61 && x <= 80) {
                    printf("The robot moves west, avoiding the cactus.\n");
                    y -= dy;
                } else {
                    printf("The robot becomes lost in the desert, never to be seen again.\n");
                    break;
                }
            } else {
                printf("The robot encounters a sandstorm in the desert, and it must navigate through it.\n");
                if (x >= 0 && x <= 20) {
                    printf("The robot moves north, avoiding the sandstorm.\n");
                    x += dx;
                } else if (x >= 21 && x <= 40) {
                    printf("The robot moves east, avoiding the sandstorm.\n");
                    y += dy;
                } else if (x >= 41 && x <= 60) {
                    printf("The robot moves south, avoiding the sandstorm.\n");
                    x -= dx;
                } else if (x >= 61 && x <= 80) {
                    printf("The robot moves west, avoiding the sandstorm.\n");
                    y -= dy;
                } else {
                    printf("The robot becomes lost in the desert, never to be seen again.\n");
                    break;
                }
            }
        } else if (dir == 1) {
            obstacle = rand() % 10;
            if (obstacle == 0) {
                printf("The robot encounters a river in the desert, and it must cross it.\n");
                if (x >= 0 && x <= 20) {
                    printf("The robot moves north, crossing the river.\n");
                    x += dx;
                } else if (x >= 21 && x <= 40) {
                    printf("The robot moves east, crossing the river.\n");
                    y += dy;
                } else if (x >= 41 && x <= 60) {
                    printf("The robot moves south, crossing the river.\n");
                    x -= dx;
                } else if (x >= 61 && x <= 80) {
                    printf("The robot moves west, crossing the river.\n");
                    y -= dy;
                } else {
                    printf("The robot becomes lost in the desert, never to be seen again.\n");
                    break;
                }
            } else {
                printf("The robot encounters a sandstorm in the desert, and it must navigate through it.\n");
                if (x >= 0 && x <= 20) {
                    printf("The robot moves north, avoiding the sandstorm.\n");
                    x += dx;
                } else if (x >= 21 && x <= 40) {
                    printf("The robot moves east, avoiding the sandstorm.\n");
                    y += dy;
                } else if (x >= 41 && x <= 60) {
                    printf("The robot moves south, avoiding the sandstorm.\n");
                    x -= dx;
                } else if (x >= 61 && x <= 80) {
                    printf("The robot moves west, avoiding the sandstorm.\n");
                    y -= dy;
                } else {
                    printf("The robot becomes lost in the desert, never to be seen again.\n");
                    break;
                }
            }
        } else if (dir == 2) {
            obstacle = rand() % 10;
            if (obstacle == 0) {
                printf("The robot encounters a mirage in the desert, and it is entranced by its beauty.\n");
                dir = 0;
            } else {
                printf("The robot encounters a sandstorm in the desert, and it must navigate through it.\n");
                if (x >= 0 && x <= 20) {
                    printf("The robot moves north, avoiding the sandstorm.\n");
                    x += dx;
                } else if (x >= 21 && x <= 40) {
                    printf("The robot moves east, avoiding the sandstorm.\n");
                    y += dy;
                } else if (x >= 41 && x <= 60) {
                    printf("The robot moves south, avoiding the sandstorm.\n");
                    x -= dx;
                } else if (x >= 61 && x <= 80) {
                    printf("The robot moves west, avoiding the sandstorm.\n");
                    y -= dy;
                } else {
                    printf("The robot becomes lost in the desert, never to be seen again.\n");
                    break;
                }
            }
        } else if (dir == 3) {
            obstacle = rand() % 10;
            if (obstacle == 0) {
                printf("The robot encounters a sandstorm in the desert, and it must navigate through it.\n");
                if (x >= 0 && x <= 20) {
                    printf("The robot moves north, avoiding the sandstorm.\n");
                    x += dx;
                } else if (x >= 21 && x <= 40) {
                    printf("The robot moves east, avoiding the sandstorm.\n");
                    y += dy;
                } else if (x >= 41 && x <= 60) {
                    printf("The robot moves south, avoiding the sandstorm.\n");
                    x -= dx;
                } else if (x >= 61 && x <= 80) {
                    printf("The robot moves west, avoiding the sandstorm.\n");
                    y -= dy;
                } else {
                    printf("The robot becomes lost in the desert, never to be seen again.\n");
                    break;
                }
            } else {
                printf("The robot encounters a river in the desert, and it must cross it.\n");
                if (x >= 0 && x <= 20) {
                    printf("The robot moves north, crossing the river.\n");
                    x += dx;
                } else if (x >= 21 && x <= 40) {
                    printf("The robot moves east, crossing the river.\n");
                    y += dy;
                } else if (x >= 41 && x <= 60) {
                    printf("The robot moves south, crossing the river.\n");
                    x -= dx;
                } else if (x >= 61 && x <= 80) {
                    printf("The robot moves west, crossing the river.\n");
                    y -= dy;
                } else {
                    printf("The robot becomes lost in the desert, never to be seen again.\n");
                    break;
                }
            }
        }
    }

    printf("The robot's journey comes to an end in the vast desert of the mind.\n");

    return 0;
}