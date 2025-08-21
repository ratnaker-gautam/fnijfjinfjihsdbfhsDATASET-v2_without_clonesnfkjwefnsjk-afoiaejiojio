//GPT-4o-mini DATASET v1.0 Category: Robot movement control ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GRID_SIZE 5

typedef enum {
    UP,
    DOWN,
    LEFT,
    RIGHT
} Direction;

typedef struct {
    int x;
    int y;
    Direction dir;
} Robot;

void initializeRobot(Robot *robot) {
    robot->x = GRID_SIZE / 2;
    robot->y = GRID_SIZE / 2;
    robot->dir = UP;
    printf("🎉 Robot initialized at position (%d, %d)!\n", robot->x, robot->y);
}

void printGrid(Robot *robot) {
    printf("\nCurrent Grid:\n");
    for (int i = 0; i < GRID_SIZE; i++) {
        for (int j = 0; j < GRID_SIZE; j++) {
            if (i == robot->y && j == robot->x) {
                printf("🤖 ");
            } else {
                printf("⬜ ");
            }
        }
        printf("\n");
    }
}

void changeDirection(Robot *robot) {
    robot->dir = rand() % 4;
    switch (robot->dir) {
        case UP: 
            printf("✨ Robot changes direction to UP! 🎈\n");
            break;
        case DOWN:
            printf("✨ Robot changes direction to DOWN! 🎈\n");
            break;
        case LEFT:
            printf("✨ Robot changes direction to LEFT! 🎈\n");
            break;
        case RIGHT:
            printf("✨ Robot changes direction to RIGHT! 🎈\n");
            break;
    }
}

void moveRobot(Robot *robot) {
    switch (robot->dir) {
        case UP:
            if (robot->y > 0) {
                robot->y--;
            }
            break;
        case DOWN:
            if (robot->y < GRID_SIZE - 1) {
                robot->y++;
            }
            break;
        case LEFT:
            if (robot->x > 0) {
                robot->x--;
            }
            break;
        case RIGHT:
            if (robot->x < GRID_SIZE - 1) {
                robot->x++;
            }
            break;
    }
    printf("💨 Robot moved to position (%d, %d)!\n", robot->x, robot->y);
}

int main() {
    srand(time(NULL));  // Seed for random movement

    Robot robot;
    initializeRobot(&robot);
    
    for (int i = 0; i < 10; i++) {  // Let the robot move for 10 iterations
        printGrid(&robot);
        changeDirection(&robot);
        moveRobot(&robot);
        printf("====================================\n");
        sleep(1);  // Wait for a second before the next move
    }

    printf("🎊 The robot has finished its dance! 🎉\n");
    return 0;
}