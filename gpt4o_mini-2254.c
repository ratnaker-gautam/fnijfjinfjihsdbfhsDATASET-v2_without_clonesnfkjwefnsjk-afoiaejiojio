//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <ncurses.h>

#define WIDTH 50
#define HEIGHT 20
#define MAX_ROOMS 10
#define ROOM_MIN_SIZE 3
#define ROOM_MAX_SIZE 6

typedef struct {
    int x, y;
    int width, height;
} Room;

typedef struct {
    char grid[HEIGHT][WIDTH];
    Room rooms[MAX_ROOMS];
    int room_count;
} Dungeon;

void init_dungeon(Dungeon* dungeon) {
    for(int y = 0; y < HEIGHT; y++)
        for(int x = 0; x < WIDTH; x++)
            dungeon->grid[y][x] = '#';  // initialize with walls
    dungeon->room_count = 0;
}

int room_intersects(Room new_room, Room* rooms, int room_count) {
    for (int i = 0; i < room_count; i++) {
        if (new_room.x < rooms[i].x + rooms[i].width &&
            new_room.x + new_room.width > rooms[i].x &&
            new_room.y < rooms[i].y + rooms[i].height &&
            new_room.y + new_room.height > rooms[i].y) {
            return 1; // Room intersects
        }
    }
    return 0; // No intersection
}

void place_room(Dungeon* dungeon, Room room) {
    for(int y = 0; y < room.height; y++) {
        for(int x = 0; x < room.width; x++) {
            dungeon->grid[room.y + y][room.x + x] = '.'; // empty space
        }
    }
}

void create_room(Dungeon* dungeon) {
    if (dungeon->room_count >= MAX_ROOMS) return;

    Room new_room;
    new_room.width = (rand() % (ROOM_MAX_SIZE - ROOM_MIN_SIZE + 1)) + ROOM_MIN_SIZE;
    new_room.height = (rand() % (ROOM_MAX_SIZE - ROOM_MIN_SIZE + 1)) + ROOM_MIN_SIZE;
    new_room.x = rand() % (WIDTH - new_room.width - 1);
    new_room.y = rand() % (HEIGHT - new_room.height - 1);

    if (!room_intersects(new_room, dungeon->rooms, dungeon->room_count)) {
        dungeon->rooms[dungeon->room_count++] = new_room;
        place_room(dungeon, new_room);
    }
    create_room(dungeon); // Recursive call to create more rooms
}

void draw_dungeon(Dungeon* dungeon) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            mvaddch(y, x, dungeon->grid[y][x]);
        }
    }
}

void start_game() {
    Dungeon dungeon;
    srand(time(NULL));
    init_dungeon(&dungeon);
    create_room(&dungeon);

    initscr();
    noecho();
    curs_set(FALSE);

    while(1) {
        draw_dungeon(&dungeon);
        refresh();
        if (getch() == 'q') break; // Quit on pressing 'q'
    }
    
    endwin();
}

int main() {
    start_game();
    return 0;
}