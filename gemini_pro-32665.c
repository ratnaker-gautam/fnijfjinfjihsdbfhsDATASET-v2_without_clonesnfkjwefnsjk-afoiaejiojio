//GEMINI-pro DATASET v1.0 Category: Pac-Man Game Clone ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Screen size
#define WIDTH 28
#define HEIGHT 31

// Pac-Man's position
int pacx, pacy;

// Ghost positions
int ghostx[4], ghosty[4];

// Ghost directions
int ghostdx[4], ghostdy[4];

// Maze map
char maze[HEIGHT][WIDTH] = {
    "############################",
    "#                    ########",
    "#                    # .  . #",
    "#                    # .  . #",
    "#                    # .  . #",
    "#                    # .  . #",
    "#                    ########",
    "#                    #      #",
    "#                    # .  . #",
    "#                    # .  . #",
    "#                    # .  . #",
    "#                    # .  . #",
    "############################",
    "#                            #",
    "#                            #",
    "#                            #",
    "#                            #",
    "#                            #",
    "#                            #",
    "#                            #",
    "#                            #",
    "############################",
};

// Initialize the game
void init_game() {
    // Set Pac-Man's position
    pacx = 14;
    pacy = 15;

    // Set the ghosts' positions
    ghostx[0] = 1;
    ghosty[0] = 1;
    ghostdx[0] = 1;
    ghostdy[0] = 0;

    ghostx[1] = 26;
    ghosty[1] = 1;
    ghostdx[1] = -1;
    ghostdy[1] = 0;

    ghostx[2] = 1;
    ghosty[2] = 28;
    ghostdx[2] = 1;
    ghostdy[2] = 0;

    ghostx[3] = 26;
    ghosty[3] = 28;
    ghostdx[3] = -1;
    ghostdy[3] = 0;
}

// Draw the game screen
void draw_screen() {
    // Clear the screen
    system("clear");

    // Draw the maze
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            printf("%c", maze[y][x]);
        }
        printf("\n");
    }

    // Draw Pac-Man
    printf("\033[0;33m");
    printf("@");
    printf("\033[0m");

    // Draw the ghosts
    printf("\033[0;31m");
    for (int i = 0; i < 4; i++) {
        printf("O");
    }
    printf("\033[0m");
}

// Update the game logic
void update_game() {
    // Move Pac-Man
    int newx = pacx + 1;
    int newy = pacy;

    if (maze[newy][newx] != '#') {
        pacx = newx;
    }

    // Move the ghosts
    for (int i = 0; i < 4; i++) {
        // Get the ghost's next position
        int newx = ghostx[i] + ghostdx[i];
        int newy = ghosty[i] + ghostdy[i];

        // Check if the ghost can move in that direction
        if (maze[newy][newx] != '#') {
            // Move the ghost
            ghostx[i] = newx;
            ghosty[i] = newy;
        } else {
            // Change the ghost's direction
            ghostdx[i] *= -1;
            ghostdy[i] *= -1;
        }
    }
}

// Check if Pac-Man has won
int check_win() {
    // Check if Pac-Man has eaten all the dots
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (maze[y][x] == '.') {
                return 0;
            }
        }
    }

    // Pac-Man has eaten all the dots
    return 1;
}

// Check if Pac-Man has lost
int check_lose() {
    // Check if Pac-Man has been caught by a ghost
    for (int i = 0; i < 4; i++) {
        if (pacx == ghostx[i] && pacy == ghosty[i]) {
            return 1;
        }
    }

    // Pac-Man has not been caught by a ghost
    return 0;
}

// Main game loop
int main() {
    // Initialize the game
    init_game();

    // Game loop
    while (!check_win() && !check_lose()) {
        // Draw the game screen
        draw_screen();

        // Update the game logic
        update_game();

        // Get input from the player
        char input = getchar();

        // Move Pac-Man
        switch (input) {
            case 'w':
                pacy--;
                break;
            case 's':
                pacy++;
                break;
            case 'a':
                pacx--;
                break;
            case 'd':
                pacx++;
                break;
        }
    }

    // Check if Pac-Man has won or lost
    if (check_win()) {
        printf("You win!\n");
    } else {
        printf("You lose!\n");
    }

    return 0;
}