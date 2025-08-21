//GPT-4o-mini DATASET v1.0 Category: Pac-Man Game Clone ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 20
#define HEIGHT 10
#define GHOST_COUNT 2
#define DOT_COUNT 10

typedef struct {
    int x, y;
} Position;

typedef struct {
    Position pos;
    int alive;
} Ghost;

typedef struct {
    Position pacman;
    int score;
    int dots;
} GameState;

void initialize_game(GameState *game) {
    game->pacman.x = WIDTH / 2;
    game->pacman.y = HEIGHT / 2;
    game->score = 0;
    game->dots = DOT_COUNT;
}

void place_ghosts(Ghost ghosts[]) {
    for (int i = 0; i < GHOST_COUNT; i++) {
        ghosts[i].pos.x = rand() % WIDTH;
        ghosts[i].pos.y = rand() % HEIGHT;
        ghosts[i].alive = 1;
    }
}

void place_dots(char board[HEIGHT][WIDTH]) {
    for (int i = 0; i < DOT_COUNT; i++) {
        int x = rand() % WIDTH;
        int y = rand() % HEIGHT;
        board[y][x] = '.';
    }
}

void draw_board(GameState *game, Ghost ghosts[], char board[HEIGHT][WIDTH]) {
    system("clear");
    printf("Score: %d\n", game->score);
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (x == game->pacman.x && y == game->pacman.y) {
                printf("P");
            } else {
                int ghost_found = 0;
                for (int g = 0; g < GHOST_COUNT; g++) {
                    if (ghosts[g].alive && ghosts[g].pos.x == x && ghosts[g].pos.y == y) {
                        printf("G");
                        ghost_found = 1;
                        break;
                    }
                }
                if (!ghost_found) {
                    printf("%c", board[y][x] ? board[y][x] : ' ');
                }
            }
        }
        printf("\n");
    }
}

int kbhit(void) {
    struct termios oldt, newt;
    int oldf;
    char ch;
    int r;
  
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);
  
    r = read(STDIN_FILENO, &ch, 1);
  
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);
  
    if(r == 1) {
        return ch;
    }
    return 0;
}

void move_ghosts(Ghost ghosts[]) {
    for (int i = 0; i < GHOST_COUNT; i++) {
        if (ghosts[i].alive) {
            ghosts[i].pos.x += (rand() % 3) - 1; // Move randomly in x direction
            ghosts[i].pos.y += (rand() % 3) - 1; // Move randomly in y direction

            // Keep ghosts within bounds
            if (ghosts[i].pos.x < 0) ghosts[i].pos.x = 0;
            if (ghosts[i].pos.x >= WIDTH) ghosts[i].pos.x = WIDTH - 1;
            if (ghosts[i].pos.y < 0) ghosts[i].pos.y = 0;
            if (ghosts[i].pos.y >= HEIGHT) ghosts[i].pos.y = HEIGHT - 1;
        }
    }
}

int main() {
    GameState game;
    Ghost ghosts[GHOST_COUNT];
    char board[HEIGHT][WIDTH] = {0};

    srand(time(NULL));
    initialize_game(&game);
    place_ghosts(ghosts);
    place_dots(board);

    while (1) {
        draw_board(&game, ghosts, board);
        move_ghosts(ghosts);

        int ch = kbhit();
        if (ch == 'w' && game.pacman.y > 0) game.pacman.y--;
        if (ch == 's' && game.pacman.y < HEIGHT - 1) game.pacman.y++;
        if (ch == 'a' && game.pacman.x > 0) game.pacman.x--;
        if (ch == 'd' && game.pacman.x < WIDTH - 1) game.pacman.x++;

        // Check for dot collection
        if (board[game.pacman.y][game.pacman.x] == '.') {
            board[game.pacman.y][game.pacman.x] = ' ';
            game.score++;
            game.dots--;
        }

        // Check for ghost collision
        for (int g = 0; g < GHOST_COUNT; g++) {
            if (ghosts[g].alive && ghosts[g].pos.x == game.pacman.x && ghosts[g].pos.y == game.pacman.y) {
                printf("Game Over! You were caught by a ghost.\n");
                return 0;
            }
        }

        if (game.dots <= 0) {
            printf("Congratulations! You collected all the dots.\n");
            break;
        }

        usleep(200000); // Delay for a short period to control speed
    }

    return 0;
}