//GPT-4o-mini DATASET v1.0 Category: Robot movement control ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define MAX_X 20
#define MAX_Y 20

typedef struct {
    int x;
    int y;
} Position;

typedef enum {
    UP,
    DOWN,
    LEFT,
    RIGHT,
    STOP
} Direction;

// Function prototypes
void initializePosition(Position *pos);
void displayGrid(Position *pos);
void moveRobot(Position *pos, Direction dir);
void clearScreen();

int main() {
    Position robotPos;
    initializePosition(&robotPos);

    Direction dir = STOP;
    
    while (1) {
        clearScreen();
        displayGrid(&robotPos);
        
        printf("Enter command (w/a/s/d to move, q to quit): ");
        char command;
        scanf(" %c", &command);
        
        switch (command) {
            case 'w':
                dir = UP;
                break;
            case 's':
                dir = DOWN;
                break;
            case 'a':
                dir = LEFT;
                break;
            case 'd':
                dir = RIGHT;
                break;
            case 'q':
                printf("Quitting...\n");
                return 0;
            default:
                dir = STOP;
                break;
        }

        moveRobot(&robotPos, dir);
        usleep(500000); // Adding a delay for smoother movement
    }

    return 0;
}

void initializePosition(Position *pos) {
    pos->x = MAX_X / 2;
    pos->y = MAX_Y / 2;
}

void displayGrid(Position *pos) {
    for (int j = 0; j < MAX_Y; j++) {
        for (int i = 0; i < MAX_X; i++) {
            if (i == pos->x && j == pos->y) {
                printf("R");
            } else {
                printf(".");
            }
        }
        printf("\n");
    }
}

void moveRobot(Position *pos, Direction dir) {
    switch (dir) {
        case UP:
            if (pos->y > 0) {
                pos->y--;
            }
            break;
        case DOWN:
            if (pos->y < MAX_Y - 1) {
                pos->y++;
            }
            break;
        case LEFT:
            if (pos->x > 0) {
                pos->x--;
            }
            break;
        case RIGHT:
            if (pos->x < MAX_X - 1) {
                pos->x++;
            }
            break;
        case STOP:
        default:
            // Do nothing
            break;
    }
}

void clearScreen() {
    // ANSI escape code to clear the console screen
    printf("\033[H\033[J");
}