//GEMINI-pro DATASET v1.0 Category: Haunted House Simulator ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#define MAX_ROOMS 10
#define MAX_SCARES 5

typedef struct {
    int x;
    int y;
} point;

typedef struct {
    point position;
    bool is_open;
    int scare_level;
} room;

typedef struct {
    room rooms[MAX_ROOMS][MAX_ROOMS];
    point player_position;
    int scares_remaining;
} haunted_house;

void initialize_house(haunted_house *house) {
    for (int i = 0; i < MAX_ROOMS; i++) {
        for (int j = 0; j < MAX_ROOMS; j++) {
            house->rooms[i][j].position.x = i;
            house->rooms[i][j].position.y = j;
            house->rooms[i][j].is_open = false;
            house->rooms[i][j].scare_level = rand() % MAX_SCARES;
        }
    }

    house->player_position.x = 0;
    house->player_position.y = 0;
    house->scares_remaining = MAX_SCARES;
}

void print_house(haunted_house *house) {
    for (int i = 0; i < MAX_ROOMS; i++) {
        for (int j = 0; j < MAX_ROOMS; j++) {
            if (house->player_position.x == i && house->player_position.y == j) {
                printf("P ");
            } else if (house->rooms[i][j].is_open) {
                printf("O ");
            } else {
                printf("X ");
            }
        }
        printf("\n");
    }
}

void move_player(haunted_house *house, char direction) {
    switch (direction) {
        case 'w':
            if (house->player_position.y > 0) {
                house->player_position.y--;
            }
            break;
        case 's':
            if (house->player_position.y < MAX_ROOMS - 1) {
                house->player_position.y++;
            }
            break;
        case 'a':
            if (house->player_position.x > 0) {
                house->player_position.x--;
            }
            break;
        case 'd':
            if (house->player_position.x < MAX_ROOMS - 1) {
                house->player_position.x++;
            }
            break;
    }
}

bool is_room_open(haunted_house *house, point position) {
    return house->rooms[position.x][position.y].is_open;
}

void open_room(haunted_house *house, point position) {
    house->rooms[position.x][position.y].is_open = true;
}

int get_room_scare_level(haunted_house *house, point position) {
    return house->rooms[position.x][position.y].scare_level;
}

void scare_player(haunted_house *house) {
    int scare_level = get_room_scare_level(house, house->player_position);
    if (scare_level > 0) {
        printf("You were scared! (%d)\n", scare_level);
        house->scares_remaining--;
    }
}

bool is_game_over(haunted_house *house) {
    return house->scares_remaining == 0;
}

int main() {
    srand(time(NULL));

    haunted_house house;
    initialize_house(&house);

    printf("Welcome to the Haunted House Simulator!\n");
    printf("Your goal is to find all the open rooms and avoid getting scared.\n");
    printf("You have %d scares remaining.\n", house.scares_remaining);

    while (!is_game_over(&house)) {
        print_house(&house);

        char direction;
        printf("Enter a direction to move (w, s, a, d): ");
        scanf(" %c", &direction);

        move_player(&house, direction);

        if (!is_room_open(&house, house.player_position)) {
            open_room(&house, house.player_position);
            scare_player(&house);
        }

        printf("\nYou have %d scares remaining.\n", house.scares_remaining);
    }

    if (house.scares_remaining == 0) {
        printf("Congratulations! You survived the haunted house!\n");
    } else {
        printf("Game over! You ran out of scares.\n");
    }

    return 0;
}