//Falcon2-11B DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_ROOM 100
#define MAX_NAME 20
#define MAX_STRING 80

typedef struct {
    char name[MAX_NAME];
    char description[MAX_STRING];
    int x, y;
} room;

room rooms[MAX_ROOM];
int room_count = 0;

void init_rooms() {
    rooms[0].x = 0;
    rooms[0].y = 0;
    strcpy(rooms[0].name, "A large room");
    strcpy(rooms[0].description, "The player starts in this room.");
    room_count++;

    rooms[1].x = 1;
    rooms[1].y = 1;
    strcpy(rooms[1].name, "A small room");
    strcpy(rooms[1].description, "There's a small passage here.");
    room_count++;

    rooms[2].x = 2;
    rooms[2].y = 2;
    strcpy(rooms[2].name, "A secret room");
    strcpy(rooms[2].description, "You can only access this room by solving a puzzle.");
    room_count++;

    rooms[3].x = 3;
    rooms[3].y = 3;
    strcpy(rooms[3].name, "A dead end");
    strcpy(rooms[3].description, "There's no way out of this room.");
    room_count++;

    rooms[4].x = 4;
    rooms[4].y = 4;
    strcpy(rooms[4].name, "A treasure room");
    strcpy(rooms[4].description, "This room is full of gold and jewels.");
    room_count++;
}

int main() {
    init_rooms();

    int x = 0;
    int y = 0;
    int direction = 0;

    while (1) {
        printf("You are in room %d at %d, %d.\n", room_count - 1, x, y);
        printf("Which direction do you want to go? (N, S, E, W)\n");
        scanf("%s", &direction);

        switch (direction) {
            case 'N':
                y++;
                break;
            case 'S':
                y--;
                break;
            case 'E':
                x++;
                break;
            case 'W':
                x--;
                break;
            default:
                printf("Invalid direction.\n");
                break;
        }

        if (x < 0 || x >= room_count || y < 0 || y >= room_count) {
            printf("You cannot go that way.\n");
        } else {
            printf("You are now in room %d at %d, %d.\n", x, y, room_count - 1);
            printf("%s\n", rooms[x].description);
        }

        printf("Do you want to continue? (Y/N)\n");
        scanf(" %c", &direction);
        if (direction!= 'Y' && direction!= 'y') {
            break;
        }
    }

    return 0;
}