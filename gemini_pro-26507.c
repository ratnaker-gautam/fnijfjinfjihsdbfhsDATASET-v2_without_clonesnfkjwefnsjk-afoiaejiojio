//GEMINI-pro DATASET v1.0 Category: Procedurally Generated Maze ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define _CRT_SECURE_NO_WARNINGS  // Don't want those annoying warnings...

// Let's give our maze some personality!
#define N_ROOMS 10        // How many rooms we want in our maze
#define ROOM_SIZE 5      // How big our rooms are
#define DOOR_CHANCE 0.5  // How likely we are to add a door between two rooms

// Now let's define some types for our maze
typedef struct {   // A room in our maze
    int north, east, south, west;  // Doors to other rooms
    int visited;                // Has this room been visited?
} room;

typedef struct {
    int num_rooms;     // How many rooms are in this maze
    room rooms[N_ROOMS][N_ROOMS];  // The actual maze
} maze;

// Some helpful functions
void init_maze(maze *m);                        // Initialize the maze
void connect_rooms(maze *m);                  // Connect the rooms with doors
void print_maze(maze *m);                    // Print the maze to the console
void solve_maze(maze *m, int x, int y);     // Solve the maze, starting at (x, y)

int main() {
    // Let's set the stage for our maze adventure!
    srand(time(NULL));  // Seed the random number generator

    maze m;
    init_maze(&m);  // Start with a clean slate
    connect_rooms(&m);  // Build those magical connections

    // Let's take a peek at our maze, shall we?
    printf("Behold, our randomly generated maze!\n");
    print_maze(&m);

    // Time to solve this bad boy!
    printf("Let's find a way out of this labyrinth!\n");
    solve_maze(&m, 0, 0);  // Start at the top-left corner

    return 0;  // And off we go!
}

// Initialize the maze
void init_maze(maze *m) {
    for (int i = 0; i < N_ROOMS; i++) {
        for (int j = 0; j < N_ROOMS; j++) {
            // Mark all rooms as unvisited and close all doors
            m->rooms[i][j].north = m->rooms[i][j].east = m->rooms[i][j].south = m->rooms[i][j].west = 0;
            m->rooms[i][j].visited = 0;
        }
    }
    m->num_rooms = N_ROOMS * N_ROOMS;
}

// Connect the rooms with doors
void connect_rooms(maze *m) {
    int i, j, dir;
    for (i = 0; i < N_ROOMS; i++) {
        for (j = 0; j < N_ROOMS; j++) {
            // For each room, try to connect it with its neighbors
            if (i > 0 && (rand() % 100) < DOOR_CHANCE * 100) {
                // Connect to the room above
                m->rooms[i][j].north = 1;
                m->rooms[i - 1][j].south = 1;
            }
            if (j < N_ROOMS - 1 && (rand() % 100) < DOOR_CHANCE * 100) {
                // Connect to the room to the right
                m->rooms[i][j].east = 1;
                m->rooms[i][j + 1].west = 1;
            }
            if (i < N_ROOMS - 1 && (rand() % 100) < DOOR_CHANCE * 100) {
                // Connect to the room below
                m->rooms[i][j].south = 1;
                m->rooms[i + 1][j].north = 1;
            }
            if (j > 0 && (rand() % 100) < DOOR_CHANCE * 100) {
                // Connect to the room to the left
                m->rooms[i][j].west = 1;
                m->rooms[i][j - 1].east = 1;
            }
        }
    }
}

// Print the maze to the console
void print_maze(maze *m) {
    int i, j;
    // Print the top border
    printf(" ___");
    for (i = 0; i < N_ROOMS * ROOM_SIZE; i++) {
        printf("__");
    }
    printf("\n");

    // Print each row of the maze
    for (i = 0; i < N_ROOMS; i++) {
        // Print the left border
        printf("|");
        // Print the rooms and their doors
        for (j = 0; j < N_ROOMS; j++) {
            if (m->rooms[i][j].north) {
                printf("   |");
            } else {
                printf(" ___|");
            }
        }
        printf("\n");

        // Print the bottom border
        printf("|");
        for (j = 0; j < N_ROOMS; j++) {
            if (m->rooms[i][j].west) {
                if (j == N_ROOMS - 1) {
                    printf("   ");
                } else {
                    printf("  _");
                }
            } else {
                if (j == N_ROOMS - 1) {
                    printf("___");
                } else {
                    printf("__");
                }
            }
        }
        printf("|\n");
    }

    // Print the bottom border
    printf(" ___");
    for (i = 0; i < N_ROOMS * ROOM_SIZE; i++) {
        printf("__");
    }
    printf("\n");
}

// Solve the maze recursively, starting at (x, y)
void solve_maze(maze *m, int x, int y) {
    if (x < 0 || x >= N_ROOMS || y < 0 || y >= N_ROOMS) {
        // We're in an invalid position, so let's go back
        return;
    }

    // Mark the current room as visited
    m->rooms[x][y].visited = 1;

    // Look for an unvisited neighbor and move towards it
    if (!m->rooms[x - 1][y].visited && m->rooms[x][y].north) {
        // Go north
        solve_maze(m, x - 1, y);
    } else if (!m->rooms[x + 1][y].visited && m->rooms[x][y].south) {
        // Go south
        solve_maze(m, x + 1, y);
    } else if (!m->rooms[x][y - 1].visited && m->rooms[x][y].west) {
        // Go west
        solve_maze(m, x, y - 1);
    } else if (!m->rooms[x][y + 1].visited && m->rooms[x][y].east) {
        // Go east
        solve_maze(m, x, y + 1);
    } else {
        // We're at a dead end, so let's go back
        return;
    }

    // If we reach the last room, we've found the exit!
    if (x == N_ROOMS - 1 && y == N_ROOMS - 1) {
        printf("Congratulations! You've escaped the maze!\n");
    }
}