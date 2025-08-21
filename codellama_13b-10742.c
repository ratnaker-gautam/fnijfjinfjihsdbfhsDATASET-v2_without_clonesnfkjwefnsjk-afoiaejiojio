//Code Llama-13B DATASET v1.0 Category: Procedurally Generated Maze ; Style: invasive
// A Procedurally Generated Maze example program in an invasive style

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 20
#define MIN_PATH 4
#define MAX_PATH 8
#define MIN_ROOM_SIZE 3
#define MAX_ROOM_SIZE 5

// Struct to represent a maze cell
typedef struct {
    int x;
    int y;
    int visited;
    int up;
    int down;
    int left;
    int right;
} Cell;

// Function to initialize a maze
void init_maze(Cell maze[WIDTH][HEIGHT]) {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            maze[i][j].x = i;
            maze[i][j].y = j;
            maze[i][j].visited = 0;
            maze[i][j].up = 1;
            maze[i][j].down = 1;
            maze[i][j].left = 1;
            maze[i][j].right = 1;
        }
    }
}

// Function to generate a random number between min and max
int rand_range(int min, int max) {
    return min + (rand() % (max - min + 1));
}

// Function to generate a maze
void generate_maze(Cell maze[WIDTH][HEIGHT]) {
    int x = rand_range(0, WIDTH - 1);
    int y = rand_range(0, HEIGHT - 1);
    int path = rand_range(MIN_PATH, MAX_PATH);
    int room_size = rand_range(MIN_ROOM_SIZE, MAX_ROOM_SIZE);
    int direction = rand_range(0, 3);

    while (path > 0) {
        // Choose a direction to move
        switch (direction) {
            case 0: // Up
                if (y - 1 >= 0 && maze[x][y - 1].visited == 0) {
                    maze[x][y].up = 0;
                    maze[x][y - 1].down = 0;
                    y--;
                }
                break;
            case 1: // Down
                if (y + 1 < HEIGHT && maze[x][y + 1].visited == 0) {
                    maze[x][y].down = 0;
                    maze[x][y + 1].up = 0;
                    y++;
                }
                break;
            case 2: // Left
                if (x - 1 >= 0 && maze[x - 1][y].visited == 0) {
                    maze[x][y].left = 0;
                    maze[x - 1][y].right = 0;
                    x--;
                }
                break;
            case 3: // Right
                if (x + 1 < WIDTH && maze[x + 1][y].visited == 0) {
                    maze[x][y].right = 0;
                    maze[x + 1][y].left = 0;
                    x++;
                }
                break;
        }

        // Mark the cell as visited
        maze[x][y].visited = 1;

        // Generate a new direction
        direction = rand_range(0, 3);

        // Reduce the path length
        path--;
    }

    // Generate a room
    for (int i = 0; i < room_size; i++) {
        maze[x][y].visited = 1;
        if (x - 1 >= 0 && maze[x - 1][y].visited == 0) {
            maze[x][y].left = 0;
            maze[x - 1][y].right = 0;
            x--;
        } else if (x + 1 < WIDTH && maze[x + 1][y].visited == 0) {
            maze[x][y].right = 0;
            maze[x + 1][y].left = 0;
            x++;
        } else if (y - 1 >= 0 && maze[x][y - 1].visited == 0) {
            maze[x][y].up = 0;
            maze[x][y - 1].down = 0;
            y--;
        } else if (y + 1 < HEIGHT && maze[x][y + 1].visited == 0) {
            maze[x][y].down = 0;
            maze[x][y + 1].up = 0;
            y++;
        }
    }
}

// Function to print the maze
void print_maze(Cell maze[WIDTH][HEIGHT]) {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            if (maze[i][j].visited == 0) {
                printf(" ");
            } else {
                printf("#");
            }
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    Cell maze[WIDTH][HEIGHT];
    init_maze(maze);
    generate_maze(maze);
    print_maze(maze);
    return 0;
}