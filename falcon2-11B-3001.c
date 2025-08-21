//Falcon2-11B DATASET v1.0 Category: Text-Based Adventure Game ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

enum Direction {
    NORTH,
    SOUTH,
    EAST,
    WEST,
    NONE
};

struct Room {
    char name[20];
    char description[100];
    int x, y;
    int next_direction;
};

struct Player {
    char name[20];
    int x, y;
};

void print_room(struct Room room);
void print_player(struct Player player);
void move_player(struct Player player, struct Room room, enum Direction direction);
void print_room_menu(struct Room room);
void print_player_menu(struct Player player);
void print_room_help(struct Room room);
void print_player_help(struct Player player);
void print_room_map(struct Room room);
void print_player_map(struct Player player);

int main() {
    srand(time(NULL));

    struct Player player;
    struct Room room;

    strcpy(player.name, "John");
    strcpy(room.name, "Lobby");
    strcpy(room.description, "You find yourself in a large lobby with a few doors leading to different parts of the building.\n");

    room.x = 0;
    room.y = 0;

    room.next_direction = NORTH;

    player.x = 0;
    player.y = 0;

    while (1) {
        print_room_menu(room);
        print_player_menu(player);
        printf("> ");

        fflush(stdout);

        scanf("%s", player.name);

        switch (player.name[0]) {
            case 'Q':
                printf("Quitting the game...\n");
                break;
            case 'R':
                print_room_help(room);
                break;
            case 'P':
                print_player_help(player);
                break;
            case 'M':
                print_room_map(room);
                break;
            case 'H':
                print_player_map(player);
                break;
            case 'C':
                printf("You cannot go that way!\n");
                break;
            case 'A':
                move_player(player, room, NORTH);
                break;
            case 'B':
                move_player(player, room, SOUTH);
                break;
            case 'L':
                move_player(player, room, EAST);
                break;
            case 'K':
                move_player(player, room, WEST);
                break;
            default:
                printf("Invalid input.\n");
                break;
        }

        fflush(stdout);

        scanf("%s", room.name);

        switch (room.name[0]) {
            case 'C':
                printf("You cannot go that way!\n");
                break;
            case 'A':
                move_player(player, room, NORTH);
                break;
            case 'B':
                move_player(player, room, SOUTH);
                break;
            case 'L':
                move_player(player, room, EAST);
                break;
            case 'K':
                move_player(player, room, WEST);
                break;
            default:
                printf("Invalid input.\n");
                break;
        }
    }

    return 0;
}

void print_room_menu(struct Room room) {
    printf("Room: %s\n", room.name);
    printf("Description: %s\n", room.description);
    printf("Directions: %s\n", "N, S, E, W");
}

void print_player_menu(struct Player player) {
    printf("Player: %s\n", player.name);
    printf("X: %d\n", player.x);
    printf("Y: %d\n", player.y);
}

void move_player(struct Player player, struct Room room, enum Direction direction) {
    switch (direction) {
        case NORTH:
            player.y++;
            break;
        case SOUTH:
            player.y--;
            break;
        case EAST:
            player.x++;
            break;
        case WEST:
            player.x--;
            break;
        default:
            break;
    }

    room.x = player.x;
    room.y = player.y;
}

void print_room_help(struct Room room) {
    printf("Room: %s\n", room.name);
    printf("Description: %s\n", room.description);
    printf("Directions: %s\n", "N, S, E, W");
}

void print_player_help(struct Player player) {
    printf("Player: %s\n", player.name);
    printf("X: %d\n", player.x);
    printf("Y: %d\n", player.y);
}

void print_room_map(struct Room room) {
    printf("Room: %s\n", room.name);
    printf("Description: %s\n", room.description);
    printf("Directions: %s\n", "N, S, E, W");
}

void print_player_map(struct Player player) {
    printf("Player: %s\n", player.name);
    printf("X: %d\n", player.x);
    printf("Y: %d\n", player.y);
}