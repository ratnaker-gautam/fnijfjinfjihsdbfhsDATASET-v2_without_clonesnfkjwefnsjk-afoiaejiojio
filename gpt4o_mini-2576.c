//GPT-4o-mini DATASET v1.0 Category: Pac-Man Game Clone ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <ncurses.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 10
#define GHOSTS 3
#define POINTS 5

// Structure to hold the position data
typedef struct {
    int x, y;
} Position;

// Structure to hold the game state
typedef struct {
    Position pacman;
    Position ghosts[GHOSTS];
    int score;
    int pointsRemaining;
} GameState;

// Function prototypes
void initGame(GameState *game);
void drawGame(GameState *game);
void updateGame(GameState *game);
int checkCollision(GameState *game);
void moveGhost(Position *ghost, Position pacman);
void cleanup();

int main() {
    GameState game;
    initGame(&game);

    while (game.pointsRemaining > 0) {
        drawGame(&game);
        
        int ch = getch();
        if (ch == 'q') {
            break; // Quit the game
        }
        
        // Handling Pac-Man movement
        switch (ch) {
            case 'w':
                if (game.pacman.y > 0) game.pacman.y--;
                break;
            case 's':
                if (game.pacman.y < HEIGHT - 1) game.pacman.y++;
                break;
            case 'a':
                if (game.pacman.x > 0) game.pacman.x--;
                break;
            case 'd':
                if (game.pacman.x < WIDTH - 1) game.pacman.x++;
                break;
        }

        updateGame(&game);
        if (checkCollision(&game)) break;

        usleep(200000); // Control game speed
    }

    cleanup();
    return 0;
}

void initGame(GameState *game) {
    srand(time(NULL));
    game->pacman.x = 1;
    game->pacman.y = 1;
    game->score = 0;
    game->pointsRemaining = POINTS;

    // Place ghosts at random positions
    for (int i = 0; i < GHOSTS; i++) {
        game->ghosts[i].x = rand() % WIDTH;
        game->ghosts[i].y = rand() % HEIGHT;
    }

    // Initialize ncurses
    initscr();
    noecho();
    keypad(stdscr, TRUE);
    curs_set(0); // Hide the cursor
    timeout(100);
}

void drawGame(GameState *game) {
    clear();
    // Draw walls
    for (int x = 0; x < WIDTH; x++) {
        mvaddch(0, x, '#');
        mvaddch(HEIGHT - 1, x, '#');
    }
    for (int y = 0; y < HEIGHT; y++) {
        mvaddch(y, 0, '#');
        mvaddch(y, WIDTH - 1, '#');
    }

    // Draw Pac-Man
    mvaddch(game->pacman.y, game->pacman.x, 'P');

    // Draw ghosts
    for (int i = 0; i < GHOSTS; i++) {
        mvaddch(game->ghosts[i].y, game->ghosts[i].x, 'G');
    }

    // Draw points
    for (int i = 0; i < game->pointsRemaining; i++) {
        mvaddch(HEIGHT - 2, i + 1, '.');
    }

    mvprintw(HEIGHT, 0, "Score: %d", game->score);
    refresh();
}

void updateGame(GameState *game) {
    // Logic for collecting points
    if (game->pacman.y == HEIGHT - 2) {
        if (game->pacman.x <= game->pointsRemaining) {
            game->score++;
            game->pointsRemaining--;
        }
    }

    // Move ghosts towards Pac-Man
    for (int i = 0; i < GHOSTS; i++) {
        moveGhost(&game->ghosts[i], game->pacman);
    }
}

int checkCollision(GameState *game) {
    for (int i = 0; i < GHOSTS; i++) {
        if (game->ghosts[i].x == game->pacman.x && game->ghosts[i].y == game->pacman.y) {
            mvprintw(HEIGHT + 1, 0, "Game Over! Final Score: %d", game->score);
            refresh();
            usleep(2000000); // Pause for a moment
            return 1; // Collision detected
        }
    }
    return 0; // No collision
}

void moveGhost(Position *ghost, Position pacman) {
    if (ghost->x < pacman.x) ghost->x++;
    else if (ghost->x > pacman.x) ghost->x--;

    if (ghost->y < pacman.y) ghost->y++;
    else if (ghost->y > pacman.y) ghost->y--;
}

void cleanup() {
    endwin(); // End ncurses mode
}