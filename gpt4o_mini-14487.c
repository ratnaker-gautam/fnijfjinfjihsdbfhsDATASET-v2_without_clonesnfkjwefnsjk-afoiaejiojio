//GPT-4o-mini DATASET v1.0 Category: Pac-Man Game Clone ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 20
#define HEIGHT 10
#define GHOSTS 3
#define GHOST_CHAR '👻'
#define PACMAN_CHAR '🍕'
#define FOOD_CHAR '🍔'
#define WALL_CHAR '🧱'
#define EMPTY_CHAR ' '

typedef struct {
    int x, y;
} Entity;

Entity pacman;
Entity ghosts[GHOSTS];
char grid[HEIGHT][WIDTH];
int food_count = 0;

// Function to set terminal to raw mode
void init_terminal() {
    struct termios new_termios, old_termios;
    tcgetattr(0, &old_termios);
    new_termios = old_termios;
    new_termios.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(0, TCSANOW, &new_termios);
}

// Function to reset terminal to old mode
void reset_terminal(struct termios old_termios) {
    tcsetattr(0, TCSANOW, &old_termios);
}

// Check if a key was pressed
int kbhit() {
    struct termios oldt, newt;
    int ch;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~ICANON;
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    ch = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    if(ch != EOF) {
        ungetc(ch, stdin);
        return 1;
    }
    return 0;
}

void initialize_game() {
    // Initialize grid
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == 0 || i == HEIGHT - 1 || j == 0 || j == WIDTH - 1) {
                grid[i][j] = WALL_CHAR;
            } else {
                grid[i][j] = EMPTY_CHAR;
                food_count++;
            }
        }
    }

    // Set initial positions
    pacman.x = 1; pacman.y = 1;
    grid[pacman.y][pacman.x] = PACMAN_CHAR;

    // Place ghosts randomly in the grid
    for (int i = 0; i < GHOSTS; i++) {
        ghosts[i].x = rand() % (WIDTH - 2) + 1;
        ghosts[i].y = rand() % (HEIGHT - 2) + 1;
        grid[ghosts[i].y][ghosts[i].x] = GHOST_CHAR;
    }

    // Place food randomly in the grid
    for (int i = 0; i < food_count / 2; i++) {
        int food_x, food_y;
        do {
            food_x = rand() % (WIDTH - 2) + 1;
            food_y = rand() % (HEIGHT - 2) + 1;
        } while (grid[food_y][food_x] != EMPTY_CHAR);
        grid[food_y][food_x] = FOOD_CHAR;
    }
}

void draw() {
    system("clear"); // Linux terminal clear
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", grid[i][j]);
        }
        printf("\n");
    }
    printf("🍽️  Yummy score: %d\n", food_count);
}

void move_ghosts() {
    for (int i = 0; i < GHOSTS; i++) {
        int old_x = ghosts[i].x;
        int old_y = ghosts[i].y;

        int dir = rand() % 4; // Random direction 0 up, 1 down, 2 left, 3 right
        switch (dir) {
            case 0: if (grid[old_y - 1][old_x] != WALL_CHAR) ghosts[i].y--; break; // Up
            case 1: if (grid[old_y + 1][old_x] != WALL_CHAR) ghosts[i].y++; break; // Down
            case 2: if (grid[old_y][old_x - 1] != WALL_CHAR) ghosts[i].x--; break; // Left
            case 3: if (grid[old_y][old_x + 1] != WALL_CHAR) ghosts[i].x++; break; // Right
        }

        grid[old_y][old_x] = EMPTY_CHAR; // Clear the old position
        grid[ghosts[i].y][ghosts[i].x] = GHOST_CHAR; // Set new position
    }
}

void update_pacman(char input) {
    int old_x = pacman.x;
    int old_y = pacman.y;

    switch (input) {
        case 'w': if (grid[old_y - 1][old_x] != WALL_CHAR) pacman.y--; break; // Up
        case 's': if (grid[old_y + 1][old_x] != WALL_CHAR) pacman.y++; break; // Down
        case 'a': if (grid[old_y][old_x - 1] != WALL_CHAR) pacman.x--; break; // Left
        case 'd': if (grid[old_y][old_x + 1] != WALL_CHAR) pacman.x++; break; // Right
    }

    // Eat food if Pac-Man moves to it
    if (grid[pacman.y][pacman.x] == FOOD_CHAR) {
        food_count--;
        grid[pacman.y][pacman.x] = PACMAN_CHAR;
    } else {
        grid[old_y][old_x] = EMPTY_CHAR; // Clear the old position
        grid[pacman.y][pacman.x] = PACMAN_CHAR; // Set new position
    }
}

int main() {
    srand(time(NULL));
    struct termios old_termios;
    init_terminal();
    tcgetattr(0, &old_termios);

    initialize_game();

    while (food_count > 0) {
        draw();
        move_ghosts();

        if (kbhit()) {
            char input = getchar();
            update_pacman(input);
        }

        // Check for ghost collision
        for (int i = 0; i < GHOSTS; i++) {
            if (pacman.x == ghosts[i].x && pacman.y == ghosts[i].y) {
                printf("💀 Oh no! The ghost caught you! Game Over!\n");
                reset_terminal(old_termios);
                return 0;
            }
        }

        usleep(100000); // Sleep for a little bit
    }

    draw();
    printf("🎉 Yum! You've eaten all the food! You win!\n");

    reset_terminal(old_termios);
    return 0;
}