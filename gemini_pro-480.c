//GEMINI-pro DATASET v1.0 Category: Text-Based Adventure Game ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROOMS 10

typedef struct {
    int id;
    char *description;
    int num_exits;
    int *exits;
} Room;

typedef struct {
    int current_room;
    int visited_rooms[MAX_ROOMS];
} Player;

void init_game(Room *rooms, Player *player) {
    // Initialize the rooms
    for (int i = 0; i < MAX_ROOMS; i++) {
        rooms[i].id = i;
        rooms[i].description = NULL;
        rooms[i].num_exits = 0;
        rooms[i].exits = NULL;
    }

    // Initialize the player
    player->current_room = 0;
    for (int i = 0; i < MAX_ROOMS; i++) {
        player->visited_rooms[i] = 0;
    }
}

void generate_rooms(Room *rooms) {
    // Generate a random number of rooms
    int num_rooms = rand() % MAX_ROOMS + 1;

    // Generate the rooms
    for (int i = 0; i < num_rooms; i++) {
        // Generate a random description
        int description_length = rand() % 100 + 1;
        char *description = malloc(description_length + 1);
        for (int j = 0; j < description_length; j++) {
            description[j] = 'a' + rand() % 26;
        }
        description[description_length] = '\0';
        rooms[i].description = description;

        // Generate a random number of exits
        int num_exits = rand() % 4 + 1;

        // Generate the exits
        int *exits = malloc(num_exits * sizeof(int));
        for (int j = 0; j < num_exits; j++) {
            exits[j] = rand() % num_rooms;
        }
        rooms[i].num_exits = num_exits;
        rooms[i].exits = exits;
    }
}

void print_room(Room *room) {
    // Print the room description
    printf("%s\n", room->description);

    // Print the exits
    printf("Exits: ");
    for (int i = 0; i < room->num_exits; i++) {
        printf("%d ", room->exits[i]);
    }
    printf("\n");
}

void play_game(Room *rooms, Player *player) {
    while (1) {
        // Print the current room
        print_room(&rooms[player->current_room]);

        // Get the player's input
        char input[100];
        printf("> ");
        scanf("%s", input);

        // Check if the player wants to quit
        if (strcmp(input, "quit") == 0) {
            break;
        }

        // Check if the player wants to move to a different room
        int room_id = atoi(input);
        if (room_id >= 0 && room_id < MAX_ROOMS) {
            // Check if the player has visited the room before
            if (player->visited_rooms[room_id] == 0) {
                // Move the player to the new room
                player->current_room = room_id;

                // Mark the room as visited
                player->visited_rooms[room_id] = 1;
            } else {
                printf("You have already visited this room.\n");
            }
        } else {
            printf("Invalid room ID.\n");
        }
    }
}

int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Initialize the game
    Room rooms[MAX_ROOMS];
    Player player;
    init_game(rooms, &player);

    // Generate the rooms
    generate_rooms(rooms);

    // Play the game
    play_game(rooms, &player);

    return 0;
}