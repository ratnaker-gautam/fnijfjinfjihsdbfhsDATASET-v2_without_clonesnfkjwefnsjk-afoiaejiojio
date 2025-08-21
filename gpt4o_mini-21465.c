//GPT-4o-mini DATASET v1.0 Category: Pac-Man Game Clone ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <signal.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 10
#define INITIAL_GHOSTS 3

typedef struct {
    int x, y;
} Position;

typedef struct {
    Position pacman;
    Position ghosts[INITIAL_GHOSTS];
    char grid[HEIGHT][WIDTH];
    int score;
} GameState;

void init_grid(GameState *game) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == 0 || i == HEIGHT - 1 || j == 0 || j == WIDTH - 1) {
                game->grid[i][j] = '#'; // Wall
            } else {
                game->grid[i][j] = '.'; // Path
            }
        }
    }
}

void place_pacman(GameState *game) {
    game->pacman.x = 1;
    game->pacman.y = 1;
    game->grid[game->pacman.y][game->pacman.x] = 'P';
}

void place_ghosts(GameState *game) {
    for (int i = 0; i < INITIAL_GHOSTS; i++) {
        game->ghosts[i].x = rand() % (WIDTH - 2) + 1; // random x
        game->ghosts[i].y = rand() % (HEIGHT - 2) + 1; // random y
        while(game->grid[game->ghosts[i].y][game->ghosts[i].x] != '.') {
            game->ghosts[i].x = rand() % (WIDTH - 2) + 1;
            game->ghosts[i].y = rand() % (HEIGHT - 2) + 1;
        }
        game->grid[game->ghosts[i].y][game->ghosts[i].x] = 'G';
    }
}

void print_grid(GameState *game) {
    system("clear");
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c ", game->grid[i][j]);
        }
        printf("\n");
    }
    printf("Score: %d\n", game->score);
}

void move_pacman(GameState *game, int dx, int dy) {
    int new_x = game->pacman.x + dx;
    int new_y = game->pacman.y + dy;
    
    if (new_x >= 1 && new_x < WIDTH - 1 && new_y >= 1 && new_y < HEIGHT - 1) {
        if (game->grid[new_y][new_x] != '#') {
            game->grid[game->pacman.y][game->pacman.x] = '.'; // Clear previous position
            game->pacman.x = new_x;
            game->pacman.y = new_y;
            game->grid[new_y][new_x] = 'P'; // Update new position
            game->score += 10;
        }
    }
}

char get_keypress() {
    struct termios oldt, newt;
    char ch;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    ch = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    return ch;
}

void move_ghosts(GameState *game) {
    for (int i = 0; i < INITIAL_GHOSTS; i++) {
        int direction = rand() % 4;
        Position *ghost = &game->ghosts[i];
        int original_x = ghost->x;
        int original_y = ghost->y;
        
        switch (direction) {
            case 0: ghost->y--; break; // Up
            case 1: ghost->y++; break; // Down
            case 2: ghost->x--; break; // Left
            case 3: ghost->x++; break; // Right
        }
        
        // Check bounds
        if (ghost->x < 1 || ghost->x >= WIDTH - 1) ghost->x = original_x;
        if (ghost->y < 1 || ghost->y >= HEIGHT - 1) ghost->y = original_y;

        // Check collision with deep blue the pacman
        if (ghost->x == game->pacman.x && ghost->y == game->pacman.y) {
            printf("Game Over! Your Score: %d\n", game->score);
            exit(0);
        }
        
        game->grid[original_y][original_x] = '.'; // Clear old ghost position
        game->grid[ghost->y][ghost->x] = 'G'; // New ghost position
    }
}

void game_loop(GameState *game) {
    while (1) {
        print_grid(game);
        char input = get_keypress();
        
        switch (input) {
            case 'w': move_pacman(game, 0, -1); break; // Up
            case 's': move_pacman(game, 0, 1); break;  // Down
            case 'a': move_pacman(game, -1, 0); break; // Left
            case 'd': move_pacman(game, 1, 0); break;  // Right
            case 'q': exit(0); // Quit game
        }
        move_ghosts(game);
    }
}

int main() {
    srand(time(0));
    GameState game;
    game.score = 0;

    init_grid(&game);
    place_pacman(&game);
    place_ghosts(&game);

    game_loop(&game);

    return 0;
}