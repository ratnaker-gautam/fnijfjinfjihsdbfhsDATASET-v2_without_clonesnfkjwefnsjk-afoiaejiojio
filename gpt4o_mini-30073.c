//GPT-4o-mini DATASET v1.0 Category: Pac-Man Game Clone ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 20
#define HEIGHT 10
#define SUPPLY '*'
#define ZOMBIE 'Z'
#define PLAYER 'P'
#define EMPTY ' '

char grid[HEIGHT][WIDTH];
int player_x, player_y;
int score = 0;

void initialize_grid() {
    for (int i = 0; i < HEIGHT; i++)
        for (int j = 0; j < WIDTH; j++)
            grid[i][j] = EMPTY;

    // Place supplies
    for (int i = 0; i < 5; i++) {
        int x = rand() % HEIGHT;
        int y = rand() % WIDTH;
        grid[x][y] = SUPPLY;
    }

    // Place zombies
    for (int i = 0; i < 3; i++) {
        int x = rand() % HEIGHT;
        int y = rand() % WIDTH;
        grid[x][y] = ZOMBIE;
    }

    // Initialize player
    player_x = HEIGHT / 2;
    player_y = WIDTH / 2;
    grid[player_x][player_y] = PLAYER;
}

void display_grid() {
    system("clear"); // Clear terminal
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++)
            printf("%c", grid[i][j]);
        printf("\n");
    }
    printf("Score: %d\n", score);
}

int get_character() {
    struct termios oldt, newt;
    int ch;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    ch = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    return ch;
}

void move_player(int dx, int dy) {
    int new_x = player_x + dx;
    int new_y = player_y + dy;

    if (new_x >= 0 && new_x < HEIGHT && new_y >= 0 && new_y < WIDTH) {
        if (grid[new_x][new_y] == SUPPLY) {
            score++;
        } else if (grid[new_x][new_y] == ZOMBIE) {
            printf("Caught by a zombie! Game Over...\n");
            exit(0);
        }

        grid[player_x][player_y] = EMPTY; // Clear the old position
        player_x = new_x;
        player_y = new_y;
        grid[player_x][player_y] = PLAYER; // Set new position
    }
}

int main() {
    srand(time(NULL));
    char command;

    initialize_grid();

    while (1) {
        display_grid();

        command = get_character();
        switch (command) {
            case 'w': move_player(-1, 0); break; // Up
            case 's': move_player(1, 0); break;  // Down
            case 'a': move_player(0, -1); break; // Left
            case 'd': move_player(0, 1); break;  // Right
            case 'q': printf("Quitting game...\n"); return 0;  
            default: printf("Invalid move!\n");
        }
    }

    return 0;
}