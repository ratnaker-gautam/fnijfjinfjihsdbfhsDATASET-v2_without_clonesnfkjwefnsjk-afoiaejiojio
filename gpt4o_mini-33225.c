//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define WIDTH 20
#define HEIGHT 10
#define ROOM_MIN_SIZE 3
#define ROOM_MAX_SIZE 6

typedef struct {
    int x, y;
} Position;

typedef struct {
    Position position;
    char symbol;
} Player;

typedef struct {
    int x, y, width, height;
} Room;

char map[HEIGHT][WIDTH];
Player player;
Room rooms[10];
int room_count = 0;

void initialize_map() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            map[y][x] = '#'; // Walls
        }
    }
}

bool room_intersects(Room new_room) {
    for (int i = 0; i < room_count; i++) {
        Room r = rooms[i];
        if (new_room.x < r.x + r.width &&
            new_room.x + new_room.width > r.x &&
            new_room.y < r.y + r.height &&
            new_room.y + new_room.height > r.y) {
            return true; // Intersection found
        }
    }
    return false; // No intersection
}

void create_room(Room room) {
    for (int y = room.y; y < room.y + room.height; y++) {
        for (int x = room.x; x < room.x + room.width; x++) {
            map[y][x] = '.'; // Room floor
        }
    }
}

void generate_rooms() {
    srand(time(NULL));
    for (int i = 0; i < 10; i++) {
        Room new_room;
        new_room.width = rand() % (ROOM_MAX_SIZE - ROOM_MIN_SIZE + 1) + ROOM_MIN_SIZE;
        new_room.height = rand() % (ROOM_MAX_SIZE - ROOM_MIN_SIZE + 1) + ROOM_MIN_SIZE;
        new_room.x = rand() % (WIDTH - new_room.width - 1);
        new_room.y = rand() % (HEIGHT - new_room.height - 1);

        if (!room_intersects(new_room)) {
            create_room(new_room);
            rooms[room_count++] = new_room;
        }
    }
}

void place_player() {
    player.position.x = rooms[0].x + rooms[0].width / 2;
    player.position.y = rooms[0].y + rooms[0].height / 2;
}

void display_map() {
    system("clear"); // Clear the screen
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (x == player.position.x && y == player.position.y) {
                printf("%c", player.symbol); // Player position
            } else {
                printf("%c", map[y][x]);
            }
        }
        printf("\n");
    }
}

void process_input() {
    char input;
    printf("Move with WASD: ");
    scanf(" %c", &input);

    int new_x = player.position.x;
    int new_y = player.position.y;
    switch (input) {
        case 'w': new_y--; break;
        case 's': new_y++; break;
        case 'a': new_x--; break;
        case 'd': new_x++; break;
        default: return; // Ignore invalid input
    }

    // Check for boundaries and walls
    if (new_x >= 0 && new_x < WIDTH && new_y >= 0 && new_y < HEIGHT && map[new_y][new_x] != '#') {
        player.position.x = new_x;
        player.position.y = new_y;
    }
}

int main() {
    player.symbol = '@'; // Player's character representation
    initialize_map();
    generate_rooms();
    place_player();

    while (true) {
        display_map();
        process_input();
    }

    return 0;
}