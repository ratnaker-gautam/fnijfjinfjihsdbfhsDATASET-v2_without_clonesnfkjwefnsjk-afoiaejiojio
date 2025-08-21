//GPT-4o-mini DATASET v1.0 Category: Robot movement control ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#define GRID_SIZE 10
#define EMPTY ' '
#define ROBOT 'R'
#define TARGET 'T'
#define OBSTACLE '#'

typedef struct {
    int x;
    int y;
} Position;

char grid[GRID_SIZE][GRID_SIZE];
Position robot;
Position target;

// Function prototypes
void initializeGrid();
void displayGrid();
void placeRobot();
void placeTarget();
void placeObstacles(int numObstacles);
void moveRobot();
int isTargetReached();
void clearScreen();

int main() {
    int moveCount = 0;
    
    initializeGrid();
    placeRobot();
    placeTarget();
    placeObstacles(5); // Place 5 obstacles
    
    while (!isTargetReached()) {
        clearScreen(); // Clear output for new display
        displayGrid();
        printf("\nRobot is at (%d, %d). Target is at (%d, %d).\n", 
               robot.x, robot.y, target.x, target.y);
        
        moveRobot();
        moveCount++;
        
        printf("Moves made: %d\n", moveCount);
        sleep(1); // Delay for 1 second for better visualization
    }
    
    clearScreen();
    displayGrid();
    printf("\nCongratulations! The robot has reached the target in %d moves!\n", moveCount);
    return 0;
}

// Function to initialize the grid
void initializeGrid() {
    for (int i = 0; i < GRID_SIZE; ++i) {
        for (int j = 0; j < GRID_SIZE; ++j) {
            grid[i][j] = EMPTY;
        }
    }
}

// Function to display the grid
void displayGrid() {
    for (int i = 0; i < GRID_SIZE; ++i) {
        for (int j = 0; j < GRID_SIZE; ++j) {
            printf("%c ", grid[i][j]);
        }
        printf("\n");
    }
}

// Place robot at a random position
void placeRobot() {
    srand(time(0));
    robot.x = rand() % GRID_SIZE;
    robot.y = rand() % GRID_SIZE;
    grid[robot.x][robot.y] = ROBOT;
}

// Place target at a random position
void placeTarget() {
    do {
        target.x = rand() % GRID_SIZE;
        target.y = rand() % GRID_SIZE;
    } while (target.x == robot.x && target.y == robot.y);
    grid[target.x][target.y] = TARGET;
}

// Place a number of obstacles in the grid
void placeObstacles(int numObstacles) {
    for (int i = 0; i < numObstacles; ++i) {
        int x, y;
        do {
            x = rand() % GRID_SIZE;
            y = rand() % GRID_SIZE;
        } while ((x == robot.x && y == robot.y) || 
                 (x == target.x && y == target.y) || 
                 (grid[x][y] == OBSTACLE));
        
        grid[x][y] = OBSTACLE;
    }
}

// Function to check if the target is reached
int isTargetReached() {
    return robot.x == target.x && robot.y == target.y;
}

// Move the robot based on user input
void moveRobot() {
    char direction;
    printf("Enter the direction to move (w/a/s/d): ");
    scanf(" %c", &direction);

    grid[robot.x][robot.y] = EMPTY; // Clear current robot position

    switch (direction) {
        case 'w':
            if (robot.x > 0 && grid[robot.x - 1][robot.y] != OBSTACLE) {
                robot.x--;
            }
            break;
        case 's':
            if (robot.x < GRID_SIZE - 1 && grid[robot.x + 1][robot.y] != OBSTACLE) {
                robot.x++;
            }
            break;
        case 'a':
            if (robot.y > 0 && grid[robot.x][robot.y - 1] != OBSTACLE) {
                robot.y--;
            }
            break;
        case 'd':
            if (robot.y < GRID_SIZE - 1 && grid[robot.x][robot.y + 1] != OBSTACLE) {
                robot.y++;
            }
            break;
        default:
            printf("Invalid move. Use w (up), s (down), a (left), d (right).\n");
            break;
    }

    grid[robot.x][robot.y] = ROBOT; // Update new robot position
}

// Function to clear the console screen
void clearScreen() {
    printf("\033[H\033[J"); // ANSI escape code to clear the screen
}