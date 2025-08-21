//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define MAP_WIDTH 20
#define MAP_HEIGHT 10
#define MAX_ROOMS 10
#define ROOM_MIN_SIZE 3
#define ROOM_MAX_SIZE 7

typedef struct {
    int x, y;
} Point;

typedef struct {
    Point position;
    int alive;
} Player;

typedef struct {
    Point position;
} Monster;

typedef struct {
    int width, height;
    char tiles[MAP_WIDTH][MAP_HEIGHT];
    int num_rooms;
} Dungeon;

void init_dungeon(Dungeon *dungeon) {
    for (int x = 0; x < MAP_WIDTH; x++)
        for (int y = 0; y < MAP_HEIGHT; y++)
            dungeon->tiles[x][y] = '#'; // wall

    dungeon->num_rooms = 0;
}

void add_room(Dungeon *dungeon, int x, int y, int w, int h) {
    for (int i = x; i < x + w; i++)
        for (int j = y; j < y + h; j++)
            dungeon->tiles[i][j] = '.'; // floor
}

void generate_dungeon(Dungeon *dungeon) {
    srand(time(NULL));
    while (dungeon->num_rooms < MAX_ROOMS) {
        int w = ROOM_MIN_SIZE + rand() % (ROOM_MAX_SIZE - ROOM_MIN_SIZE);
        int h = ROOM_MIN_SIZE + rand() % (ROOM_MAX_SIZE - ROOM_MIN_SIZE);
        int x = rand() % (MAP_WIDTH - w - 1) + 1;
        int y = rand() % (MAP_HEIGHT - h - 1) + 1;

        add_room(dungeon, x, y, w, h);
        dungeon->num_rooms++;
    }
}

void display_dungeon(const Dungeon *dungeon, const Player *player) {
    system("clear");
    for (int y = 0; y < MAP_HEIGHT; y++) {
        for (int x = 0; x < MAP_WIDTH; x++) {
            if (x == player->position.x && y == player->position.y)
                putchar('@'); // player
            else
                putchar(dungeon->tiles[x][y]);
        }
        putchar('\n');
    }
}

int kbhit() {
    struct termios oldt, newt;
    int ch;
    int oldf;

    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);

    ch = getchar();

    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);

    if(ch != EOF) {
        ungetc(ch, stdin);
        return 1;
    }
    return 0;
}

void move_player(Player *player, Dungeon *dungeon, int dx, int dy) {
    int new_x = player->position.x + dx;
    int new_y = player->position.y + dy;
    if (dungeon->tiles[new_x][new_y] != '#') { // not a wall
        player->position.x = new_x;
        player->position.y = new_y;
    }
}

int main() {
    Dungeon dungeon;
    Player player = {{1, 1}, 1}; // Initialize player at (1,1) and alive

    init_dungeon(&dungeon);
    generate_dungeon(&dungeon);

    while (player.alive) {
        display_dungeon(&dungeon, &player);

        if (kbhit()) {
            char input = getchar();
            switch (input) {
                case 'w': move_player(&player, &dungeon, 0, -1); break; // up
                case 's': move_player(&player, &dungeon, 0, 1); break;  // down
                case 'a': move_player(&player, &dungeon, -1, 0); break; // left
                case 'd': move_player(&player, &dungeon, 1, 0); break;  // right
                case 'q': player.alive = 0; break; // quit
            }
        }

        usleep(100000); // delay for smooth movement
    }

    printf("Game Over!\n");
    return 0;
}