//GEMINI-pro DATASET v1.0 Category: Haunted House Simulator ; Style: introspective
#include <stdbool.h>
#include <stdlib.h>
#include <time.h>
#include <stdio.h>

#define HOUSE_WIDTH 10
#define HOUSE_HEIGHT 10

enum room_type {
    ROOM_EMPTY,
    ROOM_DOOR,
    ROOM_MONSTER,
    ROOM_STAIRS_UP,
    ROOM_STAIRS_DOWN
};

struct room {
    enum room_type type;
    bool visited;
    struct room *north;
    struct room *east;
    struct room *south;
    struct room *west;
};

struct player {
    struct room *current_room;
    int health;
};

struct haunted_house {
    struct room *rooms[HOUSE_WIDTH][HOUSE_HEIGHT];
    struct player player;
};

void generate_house(struct haunted_house *house) {
    // Create all the rooms
    for (int x = 0; x < HOUSE_WIDTH; x++) {
        for (int y = 0; y < HOUSE_HEIGHT; y++) {
            house->rooms[x][y] = malloc(sizeof(struct room));
        }
    }

    // Set all the room types to empty
    for (int x = 0; x < HOUSE_WIDTH; x++) {
        for (int y = 0; y < HOUSE_HEIGHT; y++) {
            house->rooms[x][y]->type = ROOM_EMPTY;
        }
    }

    // Place the stairs
    house->rooms[0][0]->type = ROOM_STAIRS_UP;
    house->rooms[HOUSE_WIDTH - 1][HOUSE_HEIGHT - 1]->type = ROOM_STAIRS_DOWN;

    // Place the doors
    for (int i = 0; i < HOUSE_WIDTH * HOUSE_HEIGHT; i++) {
        int x = rand() % HOUSE_WIDTH;
        int y = rand() % HOUSE_HEIGHT;

        if (house->rooms[x][y]->type == ROOM_EMPTY) {
            house->rooms[x][y]->type = ROOM_DOOR;
        }
    }

    // Place the monsters
    for (int i = 0; i < HOUSE_WIDTH * HOUSE_HEIGHT / 10; i++) {
        int x = rand() % HOUSE_WIDTH;
        int y = rand() % HOUSE_HEIGHT;

        if (house->rooms[x][y]->type == ROOM_EMPTY) {
            house->rooms[x][y]->type = ROOM_MONSTER;
        }
    }

    // Set the player's starting room
    house->player.current_room = house->rooms[0][0];
}

void print_house(struct haunted_house *house) {
    for (int y = 0; y < HOUSE_HEIGHT; y++) {
        for (int x = 0; x < HOUSE_WIDTH; x++) {
            switch (house->rooms[x][y]->type) {
                case ROOM_EMPTY:
                    printf(" ");
                    break;
                case ROOM_DOOR:
                    printf("+");
                    break;
                case ROOM_MONSTER:
                    printf("M");
                    break;
                case ROOM_STAIRS_UP:
                    printf("U");
                    break;
                case ROOM_STAIRS_DOWN:
                    printf("D");
                    break;
            }
        }
        printf("\n");
    }
}

void play_game(struct haunted_house *house) {
    while (true) {
        // Print the house
        print_house(house);

        // Get the player's input
        printf("What do you want to do? (n, e, s, w, q)\n");
        char input;
        scanf(" %c", &input);

        // Move the player
        switch (input) {
            case 'n':
                if (house->player.current_room->north != NULL) {
                    house->player.current_room = house->player.current_room->north;
                }
                break;
            case 'e':
                if (house->player.current_room->east != NULL) {
                    house->player.current_room = house->player.current_room->east;
                }
                break;
            case 's':
                if (house->player.current_room->south != NULL) {
                    house->player.current_room = house->player.current_room->south;
                }
                break;
            case 'w':
                if (house->player.current_room->west != NULL) {
                    house->player.current_room = house->player.current_room->west;
                }
                break;
            case 'q':
                return;
        }

        // Check if the player has encountered a monster
        if (house->player.current_room->type == ROOM_MONSTER) {
            // The player loses health
            house->player.health--;

            // Print a message
            printf("You have encountered a monster!\n");
        }

        // Check if the player has reached the stairs up
        if (house->player.current_room->type == ROOM_STAIRS_UP) {
            // The player goes up a level
            house->player.current_room = house->rooms[0][0];
        }

        // Check if the player has reached the stairs down
        if (house->player.current_room->type == ROOM_STAIRS_DOWN) {
            // The player goes down a level
            house->player.current_room = house->rooms[HOUSE_WIDTH - 1][HOUSE_HEIGHT - 1];
        }

        // Check if the player has died
        if (house->player.health <= 0) {
            // The player has died
            printf("You have died!\n");
            return;
        }
    }
}

int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Create a haunted house
    struct haunted_house house;
    generate_house(&house);

    // Play the game
    play_game(&house);

    return 0;
}