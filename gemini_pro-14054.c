//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: light-weight
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>

#define MAZE_WIDTH 10
#define MAZE_HEIGHT 10

int maze[MAZE_WIDTH][MAZE_HEIGHT];
bool visited[MAZE_WIDTH][MAZE_HEIGHT];

void generate_maze() {
    for (int i = 0; i < MAZE_WIDTH; i++) {
        for (int j = 0; j < MAZE_HEIGHT; j++) {
            maze[i][j] = 1;
            visited[i][j] = false;
        }
    }

    int current_x = 0;
    int current_y = 0;

    while (true) {
        // Choose a random direction to move in
        int direction = rand() % 4;

        // Check if the chosen direction is valid
        bool valid_direction = false;
        switch (direction) {
            case 0:  // up
                if (current_y > 0 && !visited[current_x][current_y - 1]) {
                    valid_direction = true;
                }
                break;
            case 1:  // right
                if (current_x < MAZE_WIDTH - 1 && !visited[current_x + 1][current_y]) {
                    valid_direction = true;
                }
                break;
            case 2:  // down
                if (current_y < MAZE_HEIGHT - 1 && !visited[current_x][current_y + 1]) {
                    valid_direction = true;
                }
                break;
            case 3:  // left
                if (current_x > 0 && !visited[current_x - 1][current_y]) {
                    valid_direction = true;
                }
                break;
        }

        // If the chosen direction is valid, move in that direction
        if (valid_direction) {
            switch (direction) {
                case 0:  // up
                    maze[current_x][current_y - 1] = 0;
                    visited[current_x][current_y - 1] = true;
                    current_y--;
                    break;
                case 1:  // right
                    maze[current_x + 1][current_y] = 0;
                    visited[current_x + 1][current_y] = true;
                    current_x++;
                    break;
                case 2:  // down
                    maze[current_x][current_y + 1] = 0;
                    visited[current_x][current_y + 1] = true;
                    current_y++;
                    break;
                case 3:  // left
                    maze[current_x - 1][current_y] = 0;
                    visited[current_x - 1][current_y] = true;
                    current_x--;
                    break;
            }
        } else {
            // If the chosen direction is not valid, check if all directions have been
            // checked. If so, backtrack by choosing a random visited cell and setting
            // its current position to that cell.
            bool all_directions_checked = true;
            for (int i = 0; i < 4; i++) {
                switch (i) {
                    case 0:  // up
                        if (!visited[current_x][current_y - 1]) {
                            all_directions_checked = false;
                        }
                        break;
                    case 1:  // right
                        if (!visited[current_x + 1][current_y]) {
                            all_directions_checked = false;
                        }
                        break;
                    case 2:  // down
                        if (!visited[current_x][current_y + 1]) {
                            all_directions_checked = false;
                        }
                        break;
                    case 3:  // left
                        if (!visited[current_x - 1][current_y]) {
                            all_directions_checked = false;
                        }
                        break;
                }
            }

            if (all_directions_checked) {
                // If all directions have been checked, backtrack by choosing a random
                // visited cell and setting its current position to that cell.
                int random_x = rand() % MAZE_WIDTH;
                int random_y = rand() % MAZE_HEIGHT;
                while (!visited[random_x][random_y]) {
                    random_x = rand() % MAZE_WIDTH;
                    random_y = rand() % MAZE_HEIGHT;
                }
                current_x = random_x;
                current_y = random_y;
            }
        }

        // Check if the maze is complete
        bool maze_complete = true;
        for (int i = 0; i < MAZE_WIDTH; i++) {
            for (int j = 0; j < MAZE_HEIGHT; j++) {
                if (maze[i][j] == 1) {
                    maze_complete = false;
                }
            }
        }

        if (maze_complete) {
            break;
        }
    }
}

void print_maze() {
    for (int i = 0; i < MAZE_WIDTH; i++) {
        for (int j = 0; j < MAZE_HEIGHT; j++) {
            if (maze[i][j] == 1) {
                printf("#");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));

    generate_maze();
    print_maze();

    return 0;
}