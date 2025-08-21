//Falcon2-11B DATASET v1.0 Category: Maze Route Finder ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <limits.h>

// Define the maze as a 2D array of characters
int maze[100][100];

// Function to print the maze
void print_maze() {
    for (int i = 0; i < 100; i++) {
        for (int j = 0; j < 100; j++) {
            printf("%c", maze[i][j]);
        }
        printf("\n");
    }
}

// Function to check if a cell is a wall or not
bool is_wall(int x, int y) {
    return maze[x][y] == '#';
}

// Function to check if a cell is a goal or not
bool is_goal(int x, int y) {
    return maze[x][y] == 'G';
}

// Function to check if a cell is a wall or not
bool is_open(int x, int y) {
    return!is_wall(x, y) &&!is_goal(x, y);
}

// Function to find the shortest path through the maze using the A* algorithm
void find_shortest_path() {
    // Initialize the start and goal coordinates
    int start_x = 0, start_y = 0;
    int goal_x = 99, goal_y = 99;

    // Initialize the open list and closed list
    bool open_list[100][100];
    bool closed_list[100][100];
    memset(open_list, true, sizeof(open_list));
    memset(closed_list, false, sizeof(closed_list));

    // Initialize the start and goal states
    open_list[start_x][start_y] = false;
    closed_list[start_x][start_y] = true;

    // Initialize the heuristic value
    int heuristic = 0;

    // Define the Manhattan distance heuristic
    heuristic = abs(start_x - goal_x) + abs(start_y - goal_y);

    // Define the A* algorithm
    while (true) {
        // Find the cell with the lowest f-value in the open list
        int lowest_f = INT_MAX;
        int lowest_x = -1, lowest_y = -1;
        for (int i = 0; i < 100; i++) {
            for (int j = 0; j < 100; j++) {
                if (open_list[i][j] && open_list[i][j] < lowest_f) {
                    lowest_f = open_list[i][j];
                    lowest_x = i;
                    lowest_y = j;
                }
            }
        }

        // If the goal state is found, terminate the algorithm
        if (lowest_x == goal_x && lowest_y == goal_y) {
            break;
        }

        // If the cell is in the closed list, continue to the next iteration
        if (closed_list[lowest_x][lowest_y]) {
            continue;
        }

        // Add the cell to the closed list
        closed_list[lowest_x][lowest_y] = true;

        // If the cell is a wall, continue to the next iteration
        if (is_wall(lowest_x, lowest_y)) {
            continue;
        }

        // If the cell is a goal, print the shortest path and terminate the algorithm
        if (is_goal(lowest_x, lowest_y)) {
            printf("Goal reached!\n");
            printf("Shortest path: ");
            print_maze();
            break;
        }

        // Otherwise, add the cell to the open list and update the heuristic value
        open_list[lowest_x][lowest_y] = false;
        for (int i = -1; i < 2; i++) {
            for (int j = -1; j < 2; j++) {
                if (is_open(lowest_x + i, lowest_y + j)) {
                    heuristic = abs(lowest_x + i - goal_x) + abs(lowest_y + j - goal_y);
                }
            }
        }
        printf("f(%d, %d) = %d\n", lowest_x, lowest_y, heuristic);
    }
}

int main() {
    print_maze();
    find_shortest_path();
    return 0;
}