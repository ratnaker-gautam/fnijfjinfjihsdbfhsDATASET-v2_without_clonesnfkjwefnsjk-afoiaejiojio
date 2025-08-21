//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define WIDTH 10
#define HEIGHT 10
#define MAX_ROOMS 5
#define ROOM_WIDTH 3
#define ROOM_HEIGHT 3

typedef struct {
    int x, y;
} Position;

typedef struct {
    Position position;
    int health;
} Player;

typedef struct {
    Position position;
    int health;
} Enemy;

typedef struct {
    int posX;
    int posY;
    int occupied;
} Room;

char dungeon[WIDTH][HEIGHT];
Player player;
Enemy enemies[MAX_ROOMS];
Room rooms[MAX_ROOMS];

void initialize_dungeon() {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            dungeon[i][j] = '.';
        }
    }
}

void place_player() {
    player.position.x = 0;
    player.position.y = 0;
    dungeon[player.position.x][player.position.y] = '@';
}

void place_rooms() {
    srand(time(NULL));
    for (int i = 0; i < MAX_ROOMS; i++) {
        int roomX = rand() % (WIDTH - ROOM_WIDTH);
        int roomY = rand() % (HEIGHT - ROOM_HEIGHT);
        rooms[i].posX = roomX;
        rooms[i].posY = roomY;
        rooms[i].occupied = 0;

        for (int x = roomX; x < roomX + ROOM_WIDTH; x++) {
            for (int y = roomY; y < roomY + ROOM_HEIGHT; y++) {
                if (dungeon[x][y] != '.') {
                    i--; // Room collision, try again
                    break;
                }
                dungeon[x][y] = '#';
            }
        }
    }
}

void spawn_enemies() {
    for (int i = 0; i < MAX_ROOMS; i++) {
        if (rooms[i].occupied == 0) {
            enemies[i].position.x = rooms[i].posX + ROOM_WIDTH / 2;
            enemies[i].position.y = rooms[i].posY + ROOM_HEIGHT / 2;
            enemies[i].health = 10;
            rooms[i].occupied = 1;
            dungeon[enemies[i].position.x][enemies[i].position.y] = 'E';
        }
    }
}

void display_dungeon() {
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            putchar(dungeon[i][j]);
        }
        putchar('\n');
    }
}

void move_player(int dx, int dy) {
    int newX = player.position.x + dx;
    int newY = player.position.y + dy;

    if (newX >= 0 && newX < WIDTH && newY >= 0 && newY < HEIGHT) {
        if (dungeon[newX][newY] == '#') {
            printf("You cannot move into a wall!\n");
        } else if (dungeon[newX][newY] == 'E') {
            printf("You encounter an enemy!\n");
            // Combat logic can be added here
        } else {
            dungeon[player.position.x][player.position.y] = '.';
            player.position.x = newX;
            player.position.y = newY;
            dungeon[player.position.x][player.position.y] = '@';
        }
    } else {
        printf("You hit the boundary of the dungeon!\n");
    }
}

int main() {
    initialize_dungeon();
    place_rooms();
    spawn_enemies();
    place_player();

    char input;
    while (1) {
        display_dungeon();
        printf("Enter move (w/a/s/d): ");
        scanf(" %c", &input);
        switch (input) {
            case 'w':
                move_player(-1, 0);
                break;
            case 'a':
                move_player(0, -1);
                break;
            case 's':
                move_player(1, 0);
                break;
            case 'd':
                move_player(0, 1);
                break;
            case 'q':
                printf("Quitting game...\n");
                return 0;
            default:
                printf("Invalid move. Use w/a/s/d to move, q to quit.\n");
        }
    }
}