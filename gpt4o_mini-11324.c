//GPT-4o-mini DATASET v1.0 Category: Robot movement control ; Style: automated
#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <time.h>

#define MAX_MOVES 100
#define GRID_SIZE 5

typedef struct {
    int x;
    int y;
} Position;

typedef enum {
    UP,
    DOWN,
    LEFT,
    RIGHT,
    STAY
} Direction;

void printGrid(Position robotPos, int gridSize) {
    for (int i = 0; i < gridSize; i++) {
        for (int j = 0; j < gridSize; j++) {
            if (robotPos.x == i && robotPos.y == j) {
                printf("[R] ");
            } else {
                printf("[ ] ");
            }
        }
        printf("\n");
    }
    printf("\n");
}

Direction getRandomDirection() {
    return rand() % 5; // 0 to 4 for UP, DOWN, LEFT, RIGHT, STAY
}

void moveRobot(Position *robotPos, Direction dir) {
    switch(dir) {
        case UP:
            if (robotPos->x > 0) robotPos->x--;
            break;
        case DOWN:
            if (robotPos->x < GRID_SIZE - 1) robotPos->x++;
            break;
        case LEFT:
            if (robotPos->y > 0) robotPos->y--;
            break;
        case RIGHT:
            if (robotPos->y < GRID_SIZE - 1) robotPos->y++;
            break;
        case STAY:
            break;
    }
}

int main() {
    srand(time(NULL));
    
    Position robotPos = {0, 0};
    
    printf("Robot Movement Simulation\n");
    printf("Grid size: %dx%d\n", GRID_SIZE, GRID_SIZE);
    printf("Instructions:\n- The robot will move randomly in the grid.\n- The simulation will last for %d moves.\n", MAX_MOVES);
    
    for (int i = 0; i < MAX_MOVES; i++) {
        printGrid(robotPos, GRID_SIZE);
        
        Direction dir = getRandomDirection();
        moveRobot(&robotPos, dir);

        switch(dir) {
            case UP: printf("Move: UP\n"); break;
            case DOWN: printf("Move: DOWN\n"); break;
            case LEFT: printf("Move: LEFT\n"); break;
            case RIGHT: printf("Move: RIGHT\n"); break;
            case STAY: printf("Stay in place\n"); break;
        }

        usleep(500000); // Sleep for half a second
    }

    printf("Final Position: (%d, %d)\n", robotPos.x, robotPos.y);
    return 0;
}