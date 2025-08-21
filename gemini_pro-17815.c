//GEMINI-pro DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define DUNGEON_WIDTH 80
#define DUNGEON_HEIGHT 24
#define MAX_ROOMS 10

// A structure to represent a room in the dungeon
typedef struct Room {
    int x, y, width, height;
} Room;

// A structure to represent the dungeon map
typedef struct Dungeon {
    char map[DUNGEON_HEIGHT][DUNGEON_WIDTH];
    Room rooms[MAX_ROOMS];
    int num_rooms;
} Dungeon;

// Function to initialize the dungeon map
void init_dungeon(Dungeon *dungeon) {
    // Set all map tiles to empty space
    for (int i = 0; i < DUNGEON_HEIGHT; i++) {
        for (int j = 0; j < DUNGEON_WIDTH; j++) {
            dungeon->map[i][j] = ' ';
        }
    }

    // Set the number of rooms to 0
    dungeon->num_rooms = 0;
}

// Function to generate a new room in the dungeon
Room generate_room(Dungeon *dungeon) {
    // Get the dimensions of the room
    int width = rand() % 6 + 4;
    int height = rand() % 6 + 4;

    // Get the coordinates of the room
    int x = rand() % (DUNGEON_WIDTH - width - 1) + 1;
    int y = rand() % (DUNGEON_HEIGHT - height - 1) + 1;

    // Check if the room intersects with any existing rooms
    int intersects = 0;
    for (int i = 0; i < dungeon->num_rooms; i++) {
        if (intersects_rooms(dungeon->rooms[i], x, y, width, height)) {
            intersects = 1;
            break;
        }
    }

    // If the room intersects with any existing rooms, discard it and generate a new one
    if (intersects) {
        return generate_room(dungeon);
    }

    // Otherwise, add the room to the dungeon map
    dungeon->rooms[dungeon->num_rooms] = (Room){x, y, width, height};
    dungeon->num_rooms++;

    return dungeon->rooms[dungeon->num_rooms - 1];
}

// Function to check if two rooms intersect
int intersects_rooms(Room room1, int x2, int y2, int width2, int height2) {
    // Check if the two rooms overlap on the x axis
    if (x2 + width2 - 1 < room1.x || room1.x + room1.width - 1 < x2) {
        return 0;
    }

    // Check if the two rooms overlap on the y axis
    if (y2 + height2 - 1 < room1.y || room1.y + room1.height - 1 < y2) {
        return 0;
    }

    // Otherwise, the two rooms intersect
    return 1;
}

// Function to connect two rooms with a corridor
void connect_rooms(Dungeon *dungeon, Room room1, Room room2) {
    // Get the coordinates of the two rooms
    int x1 = room1.x + room1.width / 2;
    int y1 = room1.y + room1.height / 2;
    int x2 = room2.x + room2.width / 2;
    int y2 = room2.y + room2.height / 2;

    // Draw the corridor between the two rooms
    if (x1 == x2) {
        for (int i = y1; i <= y2; i++) {
            dungeon->map[i][x1] = '#';
        }
    } else if (y1 == y2) {
        for (int i = x1; i <= x2; i++) {
            dungeon->map[y1][i] = '#';
        }
    } else {
        // If the two rooms are not aligned on the x or y axis, draw a diagonal corridor
        int dx = x2 - x1;
        int dy = y2 - y1;
        int steps = abs(dx) + abs(dy);
        float x_inc = (float)dx / steps;
        float y_inc = (float)dy / steps;
        float x = x1, y = y1;
        for (int i = 0; i < steps; i++) {
            dungeon->map[(int)y][(int)x] = '#';
            x += x_inc;
            y += y_inc;
        }
    }
}

// Function to generate the dungeon map
Dungeon generate_dungeon() {
    // Initialize the dungeon map
    Dungeon dungeon;
    init_dungeon(&dungeon);

    // Generate the first room
    Room room1 = generate_room(&dungeon);

    // Generate the remaining rooms
    for (int i = 0; i < MAX_ROOMS - 1; i++) {
        Room room2 = generate_room(&dungeon);
        connect_rooms(&dungeon, room1, room2);
        room1 = room2;
    }

    // Return the dungeon map
    return dungeon;
}

// Function to print the dungeon map
void print_dungeon(Dungeon dungeon) {
    // Print the top border of the dungeon map
    printf("+");
    for (int i = 0; i < DUNGEON_WIDTH; i++) {
        printf("-");
    }
    printf("+\n");

    // Print the dungeon map
    for (int i = 0; i < DUNGEON_HEIGHT; i++) {
        printf("|");
        for (int j = 0; j < DUNGEON_WIDTH; j++) {
            printf("%c", dungeon.map[i][j]);
        }
        printf("|\n");
    }

    // Print the bottom border of the dungeon map
    printf("+");
    for (int i = 0; i < DUNGEON_WIDTH; i++) {
        printf("-");
    }
    printf("+\n");
}

// Function to play the game
void play_game(Dungeon dungeon) {
    // Get the player's starting position
    int x = 1, y = 1;

    // While the player is alive
    while (1) {
        // Print the dungeon map
        print_dungeon(dungeon);

        // Get the player's input
        char input = getchar();

        // Move the player based on the input
        switch (input) {
            case 'w':
                if (dungeon.map[y - 1][x] != '#') {
                    y--;
                }
                break;
            case 's':
                if (dungeon.map[y + 1][x] != '#') {
                    y++;
                }
                break;
            case 'a':
                if (dungeon.map[y][x - 1] != '#') {
                    x--;
                }
                break;
            case 'd':
                if (dungeon.map[y][x + 1] != '#') {
                    x++;
                }
                break;
            case 'q':
                exit(0);
                break;
        }
    }
}

int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Generate the dungeon map
    Dungeon dungeon = generate_dungeon();

    // Play the game
    play_game(dungeon);

    return 0;
}