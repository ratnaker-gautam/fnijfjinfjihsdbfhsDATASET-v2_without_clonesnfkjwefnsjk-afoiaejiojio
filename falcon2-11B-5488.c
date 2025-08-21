//Falcon2-11B DATASET v1.0 Category: Procedural Space Adventure ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int x;
    int y;
    int z;
} Position;

typedef struct {
    char name[50];
    int health;
    Position position;
} Entity;

void moveEntity(Entity* entity, Position* newPosition) {
    entity->position.x = newPosition->x;
    entity->position.y = newPosition->y;
    entity->position.z = newPosition->z;
}

int main() {
    Entity player;
    Position newPosition;

    printf("Welcome to the Space Adventure!\n");

    // Create the player entity
    strcpy(player.name, "Captain James Turing");
    player.health = 100;
    newPosition.x = 10;
    newPosition.y = 10;
    newPosition.z = 0;

    moveEntity(&player, &newPosition);

    // Print the player's position
    printf("The player is located at %d, %d, %d.\n", player.position.x, player.position.y, player.position.z);

    // Move the player to a new position
    newPosition.x = 20;
    newPosition.y = 20;
    newPosition.z = 5;
    moveEntity(&player, &newPosition);

    // Print the updated player's position
    printf("The player is now located at %d, %d, %d.\n", player.position.x, player.position.y, player.position.z);

    return 0;
}