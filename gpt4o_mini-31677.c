//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define WIDTH 20
#define HEIGHT 10
#define ROOMS 5

typedef struct {
    int x, y;
} Position;

char dungeon[HEIGHT][WIDTH];

void initialize_dungeon() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            dungeon[y][x] = '#'; // Walls
        }
    }
}

void create_room(int x, int y) {
    for (int i = y; i < y + 3; i++) {
        for (int j = x; j < x + 5; j++) {
            if (i < HEIGHT && j < WIDTH) {
                dungeon[i][j] = '.'; // Floor
            }
        }
    }
}

void generate_dungeon() {
    srand(time(NULL));
    for (int r = 0; r < ROOMS; r++) {
        int x = rand() % (WIDTH - 5);
        int y = rand() % (HEIGHT - 3);
        create_room(x, y);
    }
}

void display_dungeon(Position player_pos) {
    system("clear"); // Clear the terminal
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (player_pos.x == x && player_pos.y == y) {
                printf("@"); // Player
            } else {
                printf("%c", dungeon[y][x]);
            }
        }
        printf("\n");
    }
}

void move_player(Position *player_pos, int dx, int dy) {
    int new_x = player_pos->x + dx;
    int new_y = player_pos->y + dy;

    if (new_x >= 0 && new_x < WIDTH && new_y >= 0 && new_y < HEIGHT && dungeon[new_y][new_x] != '#') {
        player_pos->x = new_x;
        player_pos->y = new_y;
    }
}

int main() {
    Position player_pos = {1, 1}; // Starting position

    initialize_dungeon();
    generate_dungeon();

    char input;
    while (1) {
        display_dungeon(player_pos);
        printf("Move (w/a/s/d) or quit (q): ");
        input = getchar();
        getchar(); // To consume the newline character

        if (input == 'q') {
            break;
        } else if (input == 'w') {
            move_player(&player_pos, 0, -1); // Up
        } else if (input == 'a') {
            move_player(&player_pos, -1, 0); // Left
        } else if (input == 's') {
            move_player(&player_pos, 0, 1); // Down
        } else if (input == 'd') {
            move_player(&player_pos, 1, 0); // Right
        }
    }
    
    return 0;
}