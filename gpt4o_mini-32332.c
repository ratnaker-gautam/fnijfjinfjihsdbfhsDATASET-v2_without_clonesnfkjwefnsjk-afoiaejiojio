//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define DUNGEON_WIDTH 20
#define DUNGEON_HEIGHT 10
#define ROOM_COUNT 5
#define MAX_MONSTERS 10

typedef struct {
    int x;
    int y;
    char symbol;
} Entity;

typedef struct {
    int x1, y1; // top left corner
    int x2, y2; // bottom right corner
} Room;

char dungeon[DUNGEON_HEIGHT][DUNGEON_WIDTH];
Room rooms[ROOM_COUNT];
Entity monsters[MAX_MONSTERS];
int monster_count = 0;

void generate_dungeon();
void create_rooms();
void place_monsters();
void draw_dungeon();
void player_action();
void clear_input_buffer();

int main() {
    srand(time(NULL));
    generate_dungeon();
    while (1) {
        draw_dungeon();
        player_action();
    }
    return 0;
}

void generate_dungeon() {
    for (int y = 0; y < DUNGEON_HEIGHT; y++) {
        for (int x = 0; x < DUNGEON_WIDTH; x++) {
            dungeon[y][x] = '#'; // wall
        }
    }
    create_rooms();
    place_monsters();
}

void create_rooms() {
    for (int i = 0; i < ROOM_COUNT; i++) {
        int w = rand() % 4 + 3; // room width
        int h = rand() % 3 + 2; // room height
        int x = rand() % (DUNGEON_WIDTH - w - 1) + 1;
        int y = rand() % (DUNGEON_HEIGHT - h - 1) + 1;

        rooms[i] = (Room){x, y, x + w - 1, y + h - 1};

        for (int j = y; j <= y + h; j++) {
            for (int k = x; k <= x + w; k++) {
                dungeon[j][k] = '.'; // floor
            }
        }
    }
}

void place_monsters() {
    monster_count = rand() % MAX_MONSTERS + 1; // random number of monsters
    for (int i = 0; i < monster_count; i++) {
        int x, y;
        do {
            x = rand() % (DUNGEON_WIDTH - 2) + 1;
            y = rand() % (DUNGEON_HEIGHT - 2) + 1;
        } while (dungeon[y][x] != '.'); // Ensure monster doesn't spawn on wall

        monsters[i] = (Entity){x, y, 'M'}; // M for a monster
        dungeon[y][x] = 'M'; // Place monster in the dungeon
    }
}

void draw_dungeon() {
    system("clear"); // Clear terminal

    for (int y = 0; y < DUNGEON_HEIGHT; y++) {
        for (int x = 0; x < DUNGEON_WIDTH; x++) {
            putchar(dungeon[y][x]);
        }
        putchar('\n');
    }
}

void player_action() {
    printf("Enter your action (w/a/s/d): ");
    char action;
    scanf(" %c", &action);
    clear_input_buffer();

    // Here you can add logic to move the player around the dungeon
    // or interact with monsters/treasures
    if (action == 'q') {
        printf("Game exited!\n");
        exit(0);
    }
}

void clear_input_buffer() {
    while (getchar() != '\n'); // Clear the input buffer
}