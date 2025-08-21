//GPT-4o-mini DATASET v1.0 Category: Pac-Man Game Clone ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 10
#define INITIAL_GHOSTS 3
#define INITIAL_COINS 5
#define MAX_GHOSTS 5

typedef struct {
    int x, y;
} Position;

typedef struct {
    Position pos;
    int alive;
} Ghost;

typedef struct {
    Position pos;
    int score;
} Player;

char grid[HEIGHT][WIDTH];
Player player;
Ghost ghosts[MAX_GHOSTS];
int ghost_count = INITIAL_GHOSTS;
int coins_collected = 0;

void initialize_grid() {
    for(int i = 0; i < HEIGHT; i++) {
        for(int j = 0; j < WIDTH; j++) {
            grid[i][j] = (i == 0 || i == HEIGHT-1 || j == 0 || j == WIDTH-1) ? '#' : ' ';
        }
    }
}

void place_initial_entities() {
    player.pos.x = 1;
    player.pos.y = 1;
    grid[player.pos.y][player.pos.x] = 'P';
    
    srand(time(NULL));
    for(int i = 0; i < INITIAL_COINS; i++) {
        int coin_x, coin_y;
        do {
            coin_x = rand() % (WIDTH - 2) + 1;
            coin_y = rand() % (HEIGHT - 2) + 1;
        } while(grid[coin_y][coin_x] != ' ');  // Ensure it's empty
        grid[coin_y][coin_x] = 'C';
    }

    for(int i = 0; i < INITIAL_GHOSTS; i++) {
        ghosts[i].pos.x = rand() % (WIDTH - 2) + 1;
        ghosts[i].pos.y = rand() % (HEIGHT - 2) + 1;
        ghosts[i].alive = 1;
        grid[ghosts[i].pos.y][ghosts[i].pos.x] = 'G';
    }
}

void display_grid() {
    printf("\033[H\033[J"); // Clear screen
    for(int i = 0; i < HEIGHT; i++) {
        for(int j = 0; j < WIDTH; j++) {
            printf("%c", grid[i][j]);
        }
        printf("\n");
    }
    printf("Score: %d\n", player.score);
    printf("Collected Coins: %d\n", coins_collected);
}

char getch() {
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

void move_player(char direction) {
    int new_x = player.pos.x;
    int new_y = player.pos.y;

    switch (direction) {
        case 'w': new_y--; break;
        case 's': new_y++; break;
        case 'a': new_x--; break;
        case 'd': new_x++; break;
    }

    if (grid[new_y][new_x] != '#' && new_x > 0 && new_x < WIDTH - 1 && new_y > 0 && new_y < HEIGHT - 1) {
        if (grid[new_y][new_x] == 'C') {
            player.score += 10;
            coins_collected++;
        }
        grid[player.pos.y][player.pos.x] = ' ';
        player.pos.x = new_x;
        player.pos.y = new_y;
        grid[player.pos.y][player.pos.x] = 'P';
    }
}

void move_ghosts() {
    for (int i = 0; i < ghost_count; i++) {
        if (ghosts[i].alive) {
            int direction = rand() % 4;
            int new_x = ghosts[i].pos.x;
            int new_y = ghosts[i].pos.y;

            switch (direction) {
                case 0: new_y--; break; // Up
                case 1: new_y++; break; // Down
                case 2: new_x--; break; // Left
                case 3: new_x++; break; // Right
            }

            if (grid[new_y][new_x] != '#' && new_x > 0 && new_x < WIDTH - 1 && new_y > 0 && new_y < HEIGHT - 1) {
                grid[ghosts[i].pos.y][ghosts[i].pos.x] = ' ';
                ghosts[i].pos.x = new_x;
                ghosts[i].pos.y = new_y;
                grid[ghosts[i].pos.y][ghosts[i].pos.x] = 'G';
            }
        }
    }
}

int check_collision() {
    for (int i = 0; i < ghost_count; i++) {
        if (ghosts[i].alive && ghosts[i].pos.x == player.pos.x && ghosts[i].pos.y == player.pos.y) {
            return 1; // Collision with a ghost
        }
    }
    return 0; // No collision
}

int main() {
    initialize_grid();
    place_initial_entities();

    while (1) {
        display_grid();
        move_ghosts();

        if (check_collision()) {
            printf("You were caught by a ghost! Game Over.\n");
            break;
        }

        char input = getch();

        if (input == 'q') {
            printf("Exiting the game.\n");
            break;
        }

        move_player(input);
    }

    return 0;
}