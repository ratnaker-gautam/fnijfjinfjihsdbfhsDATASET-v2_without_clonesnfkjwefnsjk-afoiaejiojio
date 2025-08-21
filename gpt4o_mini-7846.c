//GPT-4o-mini DATASET v1.0 Category: Pac-Man Game Clone ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 10
#define MAX_INSTRUCTIONS 4

typedef struct {
    int x, y;
} Player;

typedef struct {
    char grid[HEIGHT][WIDTH];
    int dots_remaining;
} Game;

void initialize_game(Game *game) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (x == 0 || x == WIDTH - 1 || y == 0 || y == HEIGHT - 1) {
                game->grid[y][x] = '#'; // Wall
            } else {
                game->grid[y][x] = '.'; // Dot
                game->dots_remaining++;
            }
        }
    }
}

void draw_game(Game *game, Player *player) {
    system("clear"); // Clear terminal for redrawing
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (y == player->y && x == player->x) {
                printf("P "); // Player
            } else {
                printf("%c ", game->grid[y][x]);
            }
        }
        printf("\n");
    }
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

void move_player(Game *game, Player *player, int dx, int dy) {
    int new_x = player->x + dx;
    int new_y = player->y + dy;
    
    // Check for wall collision
    if (game->grid[new_y][new_x] != '#') {
        // Check for dot collection
        if (game->grid[new_y][new_x] == '.') {
            game->dots_remaining--;
        }
        player->x = new_x;
        player->y = new_y;
    }
}

int main() {
    Game game;
    Player player = {1, 1}; // Initial position of Player
    char input;

    initialize_game(&game);
    
    while (game.dots_remaining > 0) {
        draw_game(&game, &player);
        
        input = kbhit();
        switch (input) {
            case 'w': move_player(&game, &player, 0, -1); break; // Up
            case 's': move_player(&game, &player, 0, 1); break;  // Down
            case 'a': move_player(&game, &player, -1, 0); break; // Left
            case 'd': move_player(&game, &player, 1, 0); break;  // Right
        }

        usleep(100000); // Sleep for 100ms
    }

    printf("Congratulations! You've collected all the dots!\n");
    return 0;
}