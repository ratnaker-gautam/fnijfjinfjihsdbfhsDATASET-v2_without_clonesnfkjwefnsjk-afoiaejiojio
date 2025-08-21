//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_ROOMS 10
#define ROOM_SIZE 5
#define PLAYER_SYMBOL 'P'
#define MONSTER_SYMBOL 'M'
#define EMPTY_SYMBOL '.'

typedef struct {
    int x, y;
} Position;

typedef struct {
    Position pos;
    int health;
} Monster;

typedef struct {
    char grid[ROOM_SIZE][ROOM_SIZE];
    Monster monsters[MAX_ROOMS];
    int monster_count;
} Room;

void init_room(Room *room) {
    room->monster_count = 0;
    memset(room->grid, EMPTY_SYMBOL, sizeof(room->grid));
}

void place_player(Room *room, Position player_pos) {
    room->grid[player_pos.x][player_pos.y] = PLAYER_SYMBOL;
}

void add_monster(Room *room, Position monster_pos) {
    if (room->monster_count < MAX_ROOMS) {
        room->monsters[room->monster_count].pos = monster_pos;
        room->monsters[room->monster_count].health = 100;
        room->grid[monster_pos.x][monster_pos.y] = MONSTER_SYMBOL;
        room->monster_count++;
    }
}

void print_room(const Room *room) {
    for (int i = 0; i < ROOM_SIZE; i++) {
        for (int j = 0; j < ROOM_SIZE; j++) {
            putchar(room->grid[i][j]);
        }
        putchar('\n');
    }
}

void generate_monsters(Room *room) {
    for (int i = 0; i < 3; i++) {
        Position pos;
        do {
            pos.x = rand() % ROOM_SIZE;
            pos.y = rand() % ROOM_SIZE;
        } while (room->grid[pos.x][pos.y] != EMPTY_SYMBOL);
        add_monster(room, pos);
    }
}

int main() {
    srand(time(NULL));
    Room room;
    Position player_pos = {2, 2};

    init_room(&room);
    place_player(&room, player_pos);
    generate_monsters(&room);
    print_room(&room);

    char input;
    while (1) {
        printf("Enter command (w/a/s/d to move, q to quit): ");
        input = getchar();
        getchar(); // to catch the newline

        Position new_pos = player_pos;

        switch (input) {
            case 'w': new_pos.x--; break;
            case 's': new_pos.x++; break;
            case 'a': new_pos.y--; break;
            case 'd': new_pos.y++; break;
            case 'q': printf("Exiting game.\n"); return 0;
            default: continue;
        }

        if (new_pos.x < 0 || new_pos.x >= ROOM_SIZE || new_pos.y < 0 || new_pos.y >= ROOM_SIZE) {
            printf("Can't move there!\n");
            continue;
        }

        if (room.grid[new_pos.x][new_pos.y] == MONSTER_SYMBOL) {
            printf("You've encountered a monster!\n");
            for (int i = 0; i < room.monster_count; i++) {
                if (room.monsters[i].pos.x == new_pos.x && room.monsters[i].pos.y == new_pos.y) {
                    room.monsters[i].health -= 30; // Player hits the monster
                    if (room.monsters[i].health <= 0) {
                        room.grid[new_pos.x][new_pos.y] = EMPTY_SYMBOL; // Monster is defeated
                        printf("You defeated the monster!\n");
                    } else {
                        printf("Monster health: %d\n", room.monsters[i].health);
                    }
                    break;
                }
            }
        }

        room.grid[player_pos.x][player_pos.y] = EMPTY_SYMBOL; // Clear old position
        player_pos = new_pos; // Update player position
        place_player(&room, player_pos); // Place player at the new position
        print_room(&room); // Print the current state of the room
    }

    return 0;
}