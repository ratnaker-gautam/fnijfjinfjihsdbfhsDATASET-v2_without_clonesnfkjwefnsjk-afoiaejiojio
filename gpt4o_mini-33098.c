//GPT-4o-mini DATASET v1.0 Category: Pac-Man Game Clone ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define ROWS 10
#define COLS 20
#define NUM_GHOSTS 3

// Directions
typedef enum {UP, DOWN, LEFT, RIGHT, STAY} Direction;

// Game objects
typedef struct {
    int x, y; // position
} Character;

typedef struct {
    char map[ROWS][COLS];
    Character sherlock;
    Character ghosts[NUM_GHOSTS];
    int treasures;
} Game;

void initializeGame(Game* game) {
    // Setting the initial positions
    game->sherlock.x = 1; 
    game->sherlock.y = 1; 
    game->treasures = 0;

    // Initialize ghosts
    for (int i = 0; i < NUM_GHOSTS; i++) {
        game->ghosts[i].x = rand() % ROWS;
        game->ghosts[i].y = rand() % COLS;
    }

    // Sample map
    const char *sampleMap = 
        "###################\n"
        "#     #           #\n"
        "# ### # ##### ### #\n"
        "# #       #    # #\n"
        "# # ##### # ## # #\n"
        "# #     # #    # #\n"
        "# ##### # ####### #\n"
        "#         #   # #\n"
        "# ####### # # # #\n"
        "###################\n";
    
    // Load the map into game structure
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            game->map[i][j] = sampleMap[i * (COLS + 1) + j];
        }
    }
}

void printGame(const Game* game) {
    system("clear");
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (i == game->sherlock.x && j == game->sherlock.y) {
                printf("H"); // Sherlock
            } else {
                int ghostHere = 0;
                for (int g = 0; g < NUM_GHOSTS; g++) {
                    if (i == game->ghosts[g].x && j == game->ghosts[g].y) {
                        printf("G"); // Ghost
                        ghostHere = 1;
                        break;
                    }
                }
                if (!ghostHere) {
                    printf("%c", game->map[i][j]);
                }
            }
        }
        printf("\n");
    }
    printf("Treasures collected: %d\n", game->treasures);
}

int kbhit(void) {
    struct termios oldt, newt;
    int oldf;
    char ch;
    int res;

    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);

    res = read(STDIN_FILENO, &ch, 1);
    
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);
    
    return (res > 0) ? ch : 0;
}

void moveSherlock(Game* game, Direction dir) {
    int newX = game->sherlock.x;
    int newY = game->sherlock.y;

    switch (dir) {
        case UP: newX--; break;
        case DOWN: newX++; break;
        case LEFT: newY--; break;
        case RIGHT: newY++; break;
        default: break;
    }

    if (game->map[newX][newY] != '#') {
        game->sherlock.x = newX;
        game->sherlock.y = newY;

        if (game->map[newX][newY] == ' ') {
            game->treasures++;
            game->map[newX][newY] = '.';
        }
    }
}

int main() {
    Game game;
    srand(time(NULL));
    initializeGame(&game);

    while (1) {
        printGame(&game);

        if (kbhit()) {
            char ch = kbhit();
            switch (ch) {
                case 'w': moveSherlock(&game, UP); break;
                case 's': moveSherlock(&game, DOWN); break;
                case 'a': moveSherlock(&game, LEFT); break;
                case 'd': moveSherlock(&game, RIGHT); break;
                case 'q': exit(0); // Quit the game
            }
        }

        usleep(200000);
    }

    return 0;
}