//GEMINI-pro DATASET v1.0 Category: Maze Route Finder ; Style: curious
// Ah, the labyrinthine maze, a puzzling labyrinth of paths and perils.
// Our intrepid explorer, a brave soul with a keen eye, embarks on a journey to unravel its secrets.

#include <stdio.h>
#include <stdbool.h>

// Define the dimensions of our maze.
#define MAZE_WIDTH 5
#define MAZE_HEIGHT 5

// Our maze, represented as a 2D array of cells.
char maze[MAZE_HEIGHT][MAZE_WIDTH] = {
    {'#', '#', '#', '#', '#'},
    {'#', ' ', ' ', ' ', '#'},
    {'#', ' ', '#', ' ', '#'},
    {'#', ' ', ' ', ' ', '#'},
    {'#', '#', '#', '#', '#'}
};

// The possible directions our explorer can move in.
enum Directions {
    NORTH,
    EAST,
    SOUTH,
    WEST
};

// Our explorer's current position in the maze.
int explorer_x = 1;
int explorer_y = 1;

// Has our explorer successfully navigated the maze?
bool solved = false;

// Our trusty function to display the current state of the maze.
void display_maze() {
    printf("\n");
    for (int y = 0; y < MAZE_HEIGHT; y++) {
        for (int x = 0; x < MAZE_WIDTH; x++) {
            printf("%c", maze[y][x]);
        }
        printf("\n");
    }
    printf("\n");
}

// Attempt to move our explorer in the given direction.
bool move_explorer(enum Directions direction) {
    switch (direction) {
        case NORTH:
            if (explorer_y > 0 && maze[explorer_y - 1][explorer_x] != '#') {
                explorer_y--;
                return true;
            }
            break;
        case EAST:
            if (explorer_x < MAZE_WIDTH - 1 && maze[explorer_y][explorer_x + 1] != '#') {
                explorer_x++;
                return true;
            }
            break;
        case SOUTH:
            if (explorer_y < MAZE_HEIGHT - 1 && maze[explorer_y + 1][explorer_x] != '#') {
                explorer_y++;
                return true;
            }
            break;
        case WEST:
            if (explorer_x > 0 && maze[explorer_y][explorer_x - 1] != '#') {
                explorer_x--;
                return true;
            }
            break;
    }
    return false;
}

// Our recursive maze-solving algorithm.
void solve_maze() {
    // Have we reached the exit?
    if (explorer_x == MAZE_WIDTH - 2 && explorer_y == MAZE_HEIGHT - 2) {
        solved = true;
        display_maze();
        printf("Eureka! Our explorer has triumphed!\n");
        return;
    }

    // Mark our current position as visited.
    maze[explorer_y][explorer_x] = '.';

    // Attempt to move in each direction.
    for (enum Directions direction = NORTH; direction <= WEST; direction++) {
        if (!solved && move_explorer(direction)) {
            solve_maze();
        }
        // If we moved but didn't solve the maze, move back.
        move_explorer((direction + 2) % 4);
    }

    // Unmark our current position as visited.
    maze[explorer_y][explorer_x] = ' ';
}

// The main event!
int main() {
    printf("Behold, the labyrinthine maze!\n");
    display_maze();

    solve_maze();

    if (!solved) {
        printf("Alas, our explorer has lost their way.\n");
    }

    return 0;
}