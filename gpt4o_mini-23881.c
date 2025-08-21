//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define DUNGEON_WIDTH 20
#define DUNGEON_HEIGHT 10
#define MAX_ROOMS 10
#define ROOM_MIN_SIZE 3
#define ROOM_MAX_SIZE 6
#define PLAYER_SYMBOL '@'
#define WALL_SYMBOL '#'
#define EMPTY_SPACE ' '

typedef struct {
    int x, y;
    int width, height;
} Room;

char dungeon[DUNGEON_HEIGHT][DUNGEON_WIDTH];
Room rooms[MAX_ROOMS];
int num_rooms = 0;
int player_x, player_y;

void initialize_dungeon() {
    for (int y = 0; y < DUNGEON_HEIGHT; y++) {
        for (int x = 0; x < DUNGEON_WIDTH; x++) {
            dungeon[y][x] = WALL_SYMBOL;
        }
    }
}

void generate_room(Room* room) {
    room->width = rand() % (ROOM_MAX_SIZE - ROOM_MIN_SIZE + 1) + ROOM_MIN_SIZE;
    room->height = rand() % (ROOM_MAX_SIZE - ROOM_MIN_SIZE + 1) + ROOM_MIN_SIZE;
    room->x = rand() % (DUNGEON_WIDTH - room->width - 1) + 1;
    room->y = rand() % (DUNGEON_HEIGHT - room->height - 1) + 1;
}

void create_room(Room* room) {
    for (int y = room->y; y < room->y + room->height; y++) {
        for (int x = room->x; x < room->x + room->width; x++) {
            dungeon[y][x] = EMPTY_SPACE;
        }
    }
}

void create_corridor(int x1, int y1, int x2, int y2) {
    if (x1 == x2) {
        for (int y = y1; y <= y2; y++) {
            dungeon[y][x1] = EMPTY_SPACE;
        }
    } else if (y1 == y2) {
        for (int x = x1; x <= x2; x++) {
            dungeon[y1][x] = EMPTY_SPACE;
        }
    }
}

void place_rooms() {
    for (int i = 0; i < MAX_ROOMS; i++) {
        Room room;
        generate_room(&room);
        
        // Check for overlap
        int overlap = 0;
        for (int j = 0; j < num_rooms; j++) {
            if (!(room.x + room.width < rooms[j].x || 
                  room.x > rooms[j].x + rooms[j].width || 
                  room.y + room.height < rooms[j].y || 
                  room.y > rooms[j].y + rooms[j].height)) {
                overlap = 1;
                break;
            }
        }
        
        if (!overlap) {
            create_room(&room);
            if (num_rooms > 0) {
                create_corridor(rooms[num_rooms - 1].x + rooms[num_rooms - 1].width / 2,
                                rooms[num_rooms - 1].y + rooms[num_rooms - 1].height / 2,
                                room.x + room.width / 2,
                                room.y + room.height / 2);
            }
            rooms[num_rooms++] = room;
        }
    }
}

void place_player() {
    player_x = rooms[0].x + rooms[0].width / 2;
    player_y = rooms[0].y + rooms[0].height / 2;
}

void draw_dungeon() {
    system("clear");
    for (int y = 0; y < DUNGEON_HEIGHT; y++) {
        for (int x = 0; x < DUNGEON_WIDTH; x++) {
            if (x == player_x && y == player_y) {
                putchar(PLAYER_SYMBOL);
            } else {
                putchar(dungeon[y][x]);
            }
        }
        putchar('\n');
    }
}

void move_player(char direction) {
    int new_x = player_x;
    int new_y = player_y;
    
    if (direction == 'w' && player_y > 0) new_y--;
    if (direction == 's' && player_y < DUNGEON_HEIGHT - 1) new_y++;
    if (direction == 'a' && player_x > 0) new_x--;
    if (direction == 'd' && player_x < DUNGEON_WIDTH - 1) new_x++;
    
    if (dungeon[new_y][new_x] == EMPTY_SPACE) {
        player_x = new_x;
        player_y = new_y;
    }
}

int main() {
    srand(time(NULL));
    initialize_dungeon();
    place_rooms();
    place_player();
    
    char input;
    while (1) {
        draw_dungeon();
        input = getchar();
        if (input == 'q') break;
        move_player(input);
        while (getchar() != '\n'); // clear input buffer
    }
    
    return 0;
}