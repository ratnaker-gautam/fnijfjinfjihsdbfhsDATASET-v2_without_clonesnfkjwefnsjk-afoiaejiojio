//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define DUNGEON_WIDTH 20
#define DUNGEON_HEIGHT 10
#define MAX_ROOMS 5
#define ROOM_MIN_SIZE 3
#define ROOM_MAX_SIZE 5
#define WALL '#'
#define FLOOR '.'
#define PLAYER '@'

typedef struct {
    int x, y;
} Point;

typedef struct {
    Point position;
    char symbol;
} Entity;

char dungeon[DUNGEON_HEIGHT][DUNGEON_WIDTH];

void initialize_dungeon() {
    for (int i = 0; i < DUNGEON_HEIGHT; i++) {
        for (int j = 0; j < DUNGEON_WIDTH; j++) {
            dungeon[i][j] = WALL;
        }
    }
}

void generate_room(int x, int y, int width, int height) {
    for (int i = y; i < y + height; i++) {
        for (int j = x; j < x + width; j++) {
            dungeon[i][j] = FLOOR;
        }
    }
}

void generate_dungeon() {
    srand(time(NULL));
    for (int i = 0; i < MAX_ROOMS; i++) {
        int w = (rand() % (ROOM_MAX_SIZE - ROOM_MIN_SIZE + 1)) + ROOM_MIN_SIZE;
        int h = (rand() % (ROOM_MAX_SIZE - ROOM_MIN_SIZE + 1)) + ROOM_MIN_SIZE;
        int x = rand() % (DUNGEON_WIDTH - w - 1) + 1;
        int y = rand() % (DUNGEON_HEIGHT - h - 1) + 1;
        generate_room(x, y, w, h);
    }
}

void print_dungeon(Entity player) {
    system("clear");
    for (int i = 0; i < DUNGEON_HEIGHT; i++) {
        for (int j = 0; j < DUNGEON_WIDTH; j++) {
            if (i == player.position.y && j == player.position.x) {
                printf("%c", player.symbol);
            } else {
                printf("%c", dungeon[i][j]);
            }
        }
        printf("\n");
    }
}

int kbhit(void) {
    struct termios oldt, newt;
    int ch;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    ch = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    if(ch != EOF) {
        ungetc(ch, stdin);
        return 1;
    }
    return 0;
}

void move_player(Entity *player, int dx, int dy) {
    int new_x = player->position.x + dx;
    int new_y = player->position.y + dy;
    if (new_x > 0 && new_x < DUNGEON_WIDTH - 1 && new_y > 0 && new_y < DUNGEON_HEIGHT - 1 &&
        dungeon[new_y][new_x] == FLOOR) {
        player->position.x = new_x;
        player->position.y = new_y;
    }
}

int main() {
    initialize_dungeon();
    generate_dungeon();

    Entity player = { {1, 1}, PLAYER };
    dungeon[player.position.y][player.position.x] = PLAYER;

    char command;
    while (1) {
        print_dungeon(player);
        if (kbhit()) {
            command = getchar();
            switch (command) {
                case 'w': move_player(&player, 0, -1); break; // Up
                case 's': move_player(&player, 0, 1); break;  // Down
                case 'a': move_player(&player, -1, 0); break; // Left
                case 'd': move_player(&player, 1, 0); break;  // Right
                case 'q': exit(0); // Quit
            }
        }
        usleep(100000); // Sleep briefly to limit CPU usage
    }
    return 0;
}