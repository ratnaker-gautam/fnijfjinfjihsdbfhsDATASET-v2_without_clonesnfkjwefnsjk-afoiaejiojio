//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 10
#define NUM_MONSTERS 5

typedef struct {
    int x, y;
} Position;

typedef struct {
    char symbol;
    Position pos;
} Entity;

Entity player;
Entity monsters[NUM_MONSTERS];

void initialize_board(char board[HEIGHT][WIDTH]) {
    for(int i = 0; i < HEIGHT; i++) {
        for(int j = 0; j < WIDTH; j++) {
            board[i][j] = '.';
        }
    }
}

void place_player(char board[HEIGHT][WIDTH]) {
    player.pos.x = rand() % WIDTH;
    player.pos.y = rand() % HEIGHT;
    player.symbol = '@';
    board[player.pos.y][player.pos.x] = player.symbol;
}

void place_monsters(char board[HEIGHT][WIDTH]) {
    for(int i = 0; i < NUM_MONSTERS; i++) {
        do {
            monsters[i].pos.x = rand() % WIDTH;
            monsters[i].pos.y = rand() % HEIGHT;
        } while (board[monsters[i].pos.y][monsters[i].pos.x] != '.');
        monsters[i].symbol = 'M';
        board[monsters[i].pos.y][monsters[i].pos.x] = monsters[i].symbol;
    }
}

void display_board(char board[HEIGHT][WIDTH]) {
    system("clear"); // for Linux
    for(int i = 0; i < HEIGHT; i++) {
        for(int j = 0; j < WIDTH; j++) {
            putchar(board[i][j]);
        }
        putchar('\n');
    }
}

void move_player(char board[HEIGHT][WIDTH], char direction) {
    int new_x = player.pos.x;
    int new_y = player.pos.y;

    switch (direction) {
        case 'w': new_y--; break; // Up
        case 's': new_y++; break; // Down
        case 'a': new_x--; break; // Left
        case 'd': new_x++; break; // Right
    }

    if (new_x >= 0 && new_x < WIDTH && new_y >= 0 && new_y < HEIGHT) {
        board[player.pos.y][player.pos.x] = '.'; // Clear current position
        player.pos.x = new_x;
        player.pos.y = new_y;
        board[player.pos.y][player.pos.x] = player.symbol; // Update new position
    }
}

void monster_turn(char board[HEIGHT][WIDTH]) {
    for(int i = 0; i < NUM_MONSTERS; i++) {
        int dx = (player.pos.x > monsters[i].pos.x) ? 1 : ((player.pos.x < monsters[i].pos.x) ? -1 : 0);
        int dy = (player.pos.y > monsters[i].pos.y) ? 1 : ((player.pos.y < monsters[i].pos.y) ? -1 : 0);
        
        board[monsters[i].pos.y][monsters[i].pos.x] = '.'; // Clear current monster position
        
        if (dx != 0) monsters[i].pos.x += dx;
        if (dy != 0) monsters[i].pos.y += dy;

        if (monsters[i].pos.x < 0) monsters[i].pos.x = 0;
        if (monsters[i].pos.x >= WIDTH) monsters[i].pos.x = WIDTH - 1;
        if (monsters[i].pos.y < 0) monsters[i].pos.y = 0;
        if (monsters[i].pos.y >= HEIGHT) monsters[i].pos.y = HEIGHT - 1;

        board[monsters[i].pos.y][monsters[i].pos.x] = monsters[i].symbol; // Update new position
    }
}

int main() {
    srand(time(NULL));
    char board[HEIGHT][WIDTH];
    char input;

    initialize_board(board);
    place_player(board);
    place_monsters(board);

    while(1) {
        display_board(board);
        printf("Move (w/a/s/d): ");
        input = getchar();
        getchar(); // To consume the newline

        if (input == 'q') break; // Quit Game
        move_player(board, input);
        monster_turn(board);
        
        // Check for game over condition
        for(int i = 0; i < NUM_MONSTERS; i++) {
            if (monsters[i].pos.x == player.pos.x && monsters[i].pos.y == player.pos.y) {
                printf("You have been caught by a monster! Game over!\n");
                return 0;
            }
        }
    }

    printf("Thanks for playing!\n");
    return 0;
}