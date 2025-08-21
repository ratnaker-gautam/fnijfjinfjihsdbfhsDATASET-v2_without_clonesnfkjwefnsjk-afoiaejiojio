//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#include <termios.h>

#define DUNGEON_WIDTH 20
#define DUNGEON_HEIGHT 10
#define MAX_ROOMS 10
#define ROOM_MAX_SIZE 5
#define ROOM_MIN_SIZE 3

typedef struct {
    int x, y;
} Player;

typedef struct {
    int x, y, width, height;
} Room;

char dungeon[DUNGEON_HEIGHT][DUNGEON_WIDTH];
Player player;
Room rooms[MAX_ROOMS];
int num_rooms;

void initialize_dungeon() {
    for (int y = 0; y < DUNGEON_HEIGHT; y++) {
        for (int x = 0; x < DUNGEON_WIDTH; x++) {
            dungeon[y][x] = '#'; // Wall
        }
    }
}

void place_room(int room_index) {
    Room *room = &rooms[room_index];
    room->width = rand() % (ROOM_MAX_SIZE - ROOM_MIN_SIZE + 1) + ROOM_MIN_SIZE;
    room->height = rand() % (ROOM_MAX_SIZE - ROOM_MIN_SIZE + 1) + ROOM_MIN_SIZE;

    room->x = rand() % (DUNGEON_WIDTH - room->width - 1) + 1;
    room->y = rand() % (DUNGEON_HEIGHT - room->height - 1) + 1;

    for (int y = room->y; y < room->y + room->height; y++) {
        for (int x = room->x; x < room->x + room->width; x++) {
            dungeon[y][x] = '.'; // Floor
        }
    }
}

void connect_rooms(Room *room1, Room *room2) {
    int x1 = room1->x + room1->width / 2;
    int y1 = room1->y + room1->height / 2;
    int x2 = room2->x + room2->width / 2;
    int y2 = room2->y + room2->height / 2;

    if (rand() % 2) {
        // Horizontal then Vertical
        for (int x = x1; x <= x2; x++) dungeon[y1][x] = '.';
        for (int y = y1; y <= y2; y++) dungeon[y][x2] = '.';
    } else {
        // Vertical then Horizontal
        for (int y = y1; y <= y2; y++) dungeon[y][x1] = '.';
        for (int x = x1; x <= x2; x++) dungeon[y2][x] = '.';
    }
}

void generate_dungeon() {
    for (num_rooms = 0; num_rooms < MAX_ROOMS; num_rooms++) {
        place_room(num_rooms);
        if (num_rooms > 0) {
            connect_rooms(&rooms[num_rooms - 1], &rooms[num_rooms]);
        }
    }
}

void print_dungeon() {
    system("clear");
    for (int y = 0; y < DUNGEON_HEIGHT; y++) {
        for (int x = 0; x < DUNGEON_WIDTH; x++) {
            if (x == player.x && y == player.y) {
                printf("@"); // Player
            } else {
                printf("%c", dungeon[y][x]);
            }
        }
        printf("\n");
    }
}

int get_input() {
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
    int new_x = player.x + dx;
    int new_y = player.y + dy;
    if (new_x > 0 && new_x < DUNGEON_WIDTH - 1 && new_y > 0 && new_y < DUNGEON_HEIGHT - 1 &&
        dungeon[new_y][new_x] != '#') {
        player.x = new_x;
        player.y = new_y;
    }
}

int main() {
    srand(time(NULL));
    initialize_dungeon();
    generate_dungeon();
    player.x = 1;
    player.y = 1;

    while (1) {
        print_dungeon();
        int input = get_input();
        switch (input) {
            case 'w': move_player(0, -1); break; // Up
            case 's': move_player(0, 1); break;  // Down
            case 'a': move_player(-1, 0); break; // Left
            case 'd': move_player(1, 0); break;  // Right
            case 'q': return 0; // Quit
        }
    }

    return 0;
}