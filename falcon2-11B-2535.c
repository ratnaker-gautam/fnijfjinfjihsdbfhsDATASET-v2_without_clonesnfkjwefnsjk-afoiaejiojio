//Falcon2-11B DATASET v1.0 Category: Haunted House Simulator ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

struct Room {
    char name[20];
    char description[100];
    int width;
    int height;
    int x;
    int y;
    int door;
};

struct Player {
    char name[20];
    int health;
    int x;
    int y;
};

struct Room rooms[10];
struct Player player;

void createRooms() {
    // Create rooms
    strcpy(rooms[0].name, "Living Room");
    strcpy(rooms[0].description, "You are in a living room. There is a door to the west.");
    rooms[0].width = 30;
    rooms[0].height = 20;
    rooms[0].x = 10;
    rooms[0].y = 10;
    rooms[0].door = 1;

    strcpy(rooms[1].name, "Kitchen");
    strcpy(rooms[1].description, "You are in a kitchen. There is a door to the east.");
    rooms[1].width = 20;
    rooms[1].height = 15;
    rooms[1].x = 20;
    rooms[1].y = 10;
    rooms[1].door = 2;

    strcpy(rooms[2].name, "Hallway");
    strcpy(rooms[2].description, "You are in a hallway. There is a door to the south.");
    rooms[2].width = 10;
    rooms[2].height = 10;
    rooms[2].x = 30;
    rooms[2].y = 10;
    rooms[2].door = 3;

    strcpy(rooms[3].name, "Bedroom");
    strcpy(rooms[3].description, "You are in a bedroom. There is a door to the north.");
    rooms[3].width = 20;
    rooms[3].height = 15;
    rooms[3].x = 40;
    rooms[3].y = 10;
    rooms[3].door = 4;

    strcpy(rooms[4].name, "Bathroom");
    strcpy(rooms[4].description, "You are in a bathroom. There is a door to the west.");
    rooms[4].width = 15;
    rooms[4].height = 10;
    rooms[4].x = 50;
    rooms[4].y = 10;
    rooms[4].door = 1;

    strcpy(rooms[5].name, "Attic");
    strcpy(rooms[5].description, "You are in an attic. There is a door to the south.");
    rooms[5].width = 15;
    rooms[5].height = 10;
    rooms[5].x = 60;
    rooms[5].y = 10;
    rooms[5].door = 3;

    strcpy(rooms[6].name, "Basement");
    strcpy(rooms[6].description, "You are in a basement. There is a door to the north.");
    rooms[6].width = 15;
    rooms[6].height = 10;
    rooms[6].x = 70;
    rooms[6].y = 10;
    rooms[6].door = 4;

    strcpy(rooms[7].name, "Cemetery");
    strcpy(rooms[7].description, "You are in a cemetery. There is a door to the east.");
    rooms[7].width = 10;
    rooms[7].height = 10;
    rooms[7].x = 80;
    rooms[7].y = 10;
    rooms[7].door = 2;

    strcpy(rooms[8].name, "Witch's House");
    strcpy(rooms[8].description, "You are in a witch's house. There is a door to the west.");
    rooms[8].width = 20;
    rooms[8].height = 15;
    rooms[8].x = 90;
    rooms[8].y = 10;
    rooms[8].door = 1;

    strcpy(rooms[9].name, "Forest");
    strcpy(rooms[9].description, "You are in a forest. There is a door to the north.");
    rooms[9].width = 30;
    rooms[9].height = 20;
    rooms[9].x = 100;
    rooms[9].y = 10;
    rooms[9].door = 4;
}

void createPlayer() {
    strcpy(player.name, "Player");
    player.health = 100;
    player.x = 50;
    player.y = 10;
}

void movePlayer(int dx, int dy) {
    player.x += dx;
    player.y += dy;
}

void printRooms() {
    for (int i = 0; i < 10; i++) {
        printf("%s\n%s\n%d\n%d\n", rooms[i].name, rooms[i].description, rooms[i].width, rooms[i].height);
    }
}

int main() {
    createRooms();
    createPlayer();

    printRooms();

    while (player.x >= 0 && player.x <= 100 && player.y >= 0 && player.y <= 20) {
        printf("What direction would you like to move? (N, E, S, W) ");
        char direction[1];
        scanf("%c", &direction[0]);

        switch (direction[0]) {
            case 'N':
                movePlayer(0, -1);
                break;
            case 'E':
                movePlayer(1, 0);
                break;
            case 'S':
                movePlayer(0, 1);
                break;
            case 'W':
                movePlayer(-1, 0);
                break;
            default:
                printf("Invalid direction. Please try again.\n");
                break;
        }
    }

    printf("Game over!\n");

    return 0;
}